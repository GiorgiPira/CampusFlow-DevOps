#the full server.py class with the parameters
from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import urlparse, parse_qs
from pathlib import Path
import subprocess
import math

HOST = "127.0.0.1"
PORT = 8000
IMAGE = "campusflow:1.0"

HTML_FILE = Path(__file__).with_name("index.html")

FIELDS = [
    "attendees",
    "ticket",
    "sponsor",
    "fixed",
    "food",
    "noshow"
]

LIMITS = [100000, 1000000, 1000000, 1000000, 1000000, 100]

#validates the numerical parameters
def validate_parameters(parameters):
    values = []
    for field, limit in zip(FIELDS, LIMITS):
        #checks if all six parameters are provided
        if len(parameters.get(field, [])) != 1:
            return None
        try:
            number = float(parameters[field][0])
        except ValueError:
            return None
        #range of parameters
        if not math.isfinite(number) or number < 0 or number > limit:
            return None

        #attendance must be a whole number
        if field == "attendees" and not number.is_integer():
            return None
        values.append(str(number))

    return values

class Server(BaseHTTPRequestHandler):
    def respond(self, status, content, content_type="text/plain"):
        data = content.encode("utf-8")

        self.send_response(status)
        self.send_header("Content-Type", content_type + "; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        url = urlparse(self.path)

        #opens the HTML file
        if url.path in ("/", "/index.html"):
            try:
                html = HTML_FILE.read_text(encoding="utf-8")
                self.respond(200, html, "text/html")
            except OSError:
                self.respond(500, "HTML file could not be opened.")
            return

        #parameters from the website
        if url.path == "/calculate":
            parameters = parse_qs(
                url.query,
                keep_blank_values=True
            )
            values = validate_parameters(parameters)
            if values is None:
                self.respond(400, "Missing or invalid event parameters.")
                return
            try:
                result = subprocess.run(
                    ["docker", "run", "--rm", "--pull=never", IMAGE] + values,
                    capture_output=True,
                    text=True,
                    encoding="utf-8",
                    errors="replace",
                    timeout=30
                )
                if result.returncode == 0:
                    self.respond(200, result.stdout)

                elif result.returncode == 1 and \
                     "Error: expected six valid parameters" in result.stderr:
                    self.respond(400, result.stderr)

                else:
                    self.respond(500, result.stderr or "Docker execution failed")
            except subprocess.TimeoutExpired:
                self.respond(504, "Calculation took too long")
            except OSError:
                self.respond(500, "Docker could not be started")

            return

        self.respond(404, "Page not found.")

#starts the server
if __name__ == "__main__":
    server = HTTPServer((HOST, PORT), Server)
    print(f"CampusFlow server running at http://{HOST}:{PORT}")

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nServer stopped.")
    finally:
        server.server_close()
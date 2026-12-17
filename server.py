#I added the parameters from the website and also executed the C program inside Docker
from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import urlparse, parse_qs
from pathlib import Path
import subprocess

HOST = "127.0.0.1"
PORT = 8000
IMAGE = "campusflow:1.0"

HTML_FILE = Path(__file__).with_name("index.html")

class Server(BaseHTTPRequestHandler):
    def respond(self, status, content, content_type="text/plain"):
        self.send_response(status)
        self.send_header("Content-Type", content_type + "; charset=utf-8")
        self.end_headers()
        self.wfile.write(content.encode("utf-8"))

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
            parameters = parse_qs(url.query)
            fields = [
                "attendees",
                "ticket",
                "sponsor",
                "fixed",
                "food",
                "noshow"
            ]

            #checks if all six parameters are provided
            if any(len(parameters.get(field, [])) != 1 for field in fields):
                self.respond(400, "Missing or invalid event parameters.")
                return

            values = [parameters[field][0] for field in fields]

            try:
                result = subprocess.run(
                    ["docker", "run", "--rm", "--pull=never", IMAGE] + values,
                    capture_output=True,
                    text=True,
                    timeout=30
                )
                if result.returncode == 0:
                    self.respond(200, result.stdout)
                elif result.returncode == 1:
                    self.respond(400, result.stderr or "Invalid input.")
                else:
                    self.respond(500, result.stderr or "Docker execution failed.")

            except subprocess.TimeoutExpired:
                self.respond(504, "Calculation took too long.")
            except OSError:
                self.respond(500, "Docker could not be started.")

            return self.respond(404, "Page not found.")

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
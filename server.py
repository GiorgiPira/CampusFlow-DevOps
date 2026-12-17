#I connected the HTML website and checked the server.py class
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

        #opens the HTML File
        if url.path in ("/", "/index.html"):
            try:
                html = HTML_FILE.read_text(encoding="utf-8")
                self.respond(200, html, "text/html")
            except OSError:
                self.respond(500, "HTML file could not be opened.")
            return

        self.respond(404, "Page not found.")

#starts the server
if __name__ == "__main__":
    server = HTTPServer((HOST, PORT), Server)
    print(f"CampusFlow server running at http://{HOST}:{PORT}")
    server.serve_forever()
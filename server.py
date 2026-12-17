#I created the server class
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
        self.wfile.write(content.encode("utf_8"))
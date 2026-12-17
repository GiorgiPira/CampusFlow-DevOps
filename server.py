#creating the server python class in order to connect to my index.html class
from http.server import BaseHTTPRequestHandler, HTTPServer
from urllib.parse import urlparse, parse_qs
from pathlib import Path
import subprocess

HOST = "127.0.0.1"
PORT = 8000
IMAGE = "campusflow:1.0"

HTML_FILE = Path(__file__).with_name("index.html")
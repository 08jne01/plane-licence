from cryptography.hazmat.primitives.asymmetric.ed25519 import Ed25519PrivateKey, Ed25519PublicKey
from http.server import BaseHTTPRequestHandler, HTTPServer
import json


class HTTPRequestHandler(BaseHTTPRequestHandler):

    def do_GET(self):
        message = "Hello!"
        self.protocol_version = "HTTP/1.1"
        self.send_response(200)
        self.send_header("Content-Length", len(message))
        self.end_headers()
        self.wfile.write(bytes(message, "utf8"))

    def do_POST(self):
        message = "Hello!"
        print(self.request)
        self.protocol_version = "HTTP/1.1"
        self.send_response(200)
        self.send_header("Content-Length", len(message))
        self.end_headers()
        self.wfile.write(bytes(message, "utf8"))
        pass

server_address = ('', 8080)
server = HTTPServer(server_address, HTTPRequestHandler)
server.serve_forever()
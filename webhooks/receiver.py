"""Receive Camly webhooks with the standard library only, and check each signature.

    pip install git+https://github.com/o-messai/camly-python
    export CAMLY_WEBHOOK_SECRET=whsec_...     # shown once when you create the endpoint
    python receiver.py                        # listens on :8080; put it behind HTTPS
"""
import os
from http.server import BaseHTTPRequestHandler, HTTPServer

from camly import verify_webhook

SECRET = os.environ["CAMLY_WEBHOOK_SECRET"]


class Handler(BaseHTTPRequestHandler):
    def do_POST(self):
        body = self.rfile.read(int(self.headers.get("Content-Length", 0)))
        try:
            event = verify_webhook(body, self.headers.get("Camly-Signature", ""), SECRET)
        except ValueError as e:
            self.send_response(400)
            self.end_headers()
            self.wfile.write(str(e).encode())
            return
        print(event.get("type"), event.get("id"))   # incident.opened, incident.updated, incident.closed
        self.send_response(200)
        self.end_headers()


HTTPServer(("", int(os.environ.get("PORT", "8080"))), Handler).serve_forever()

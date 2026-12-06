import argparse
import functools
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
class Handler(SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cross-Origin-Opener-Policy","same-origin")
        self.send_header("Cross-Origin-Embedder-Policy","require-corp")
        self.send_header("Cache-Control","no-store")
        super().end_headers()
parser = argparse.ArgumentParser()
parser.add_argument("directory", type=Path)
parser.add_argument("address_file", type=Path, nargs="?")
args = parser.parse_args()
handler = functools.partial(Handler, directory=str(args.directory.resolve()))
with ThreadingHTTPServer(("127.0.0.1", 0), handler) as server:
    url = f"http://127.0.0.1:{server.server_port}/wavacity.html"
    print(url, flush=True)
    if args.address_file:
        args.address_file.write_text(url + "\n")
    server.serve_forever()

#!/usr/bin/env python3
"""A local registry proxy for testing issue #8: forwards metadata and tarballs to
registry.npmjs.org (tarball URLs are rewritten to point here) and makes the download of one
tarball stall: it sends the headers and the first chunk, then waits STALL seconds before the rest.
Only the first request for that tarball stalls, so a second (hedged) request is fast.

usage: server.py PORT STALL_SECONDS TARBALL_SUBSTRING
"""
import http.server, socketserver, sys, threading, time, urllib.request, gzip, json

PORT, STALL, MATCH = int(sys.argv[1]), float(sys.argv[2]), sys.argv[3]
UP = "https://registry.npmjs.org"
lock = threading.Lock()
stalled = {"done": False}
log = []

class H(http.server.BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    def log_message(self, *a): pass
    def do_GET(self):
        path = self.path
        t0 = time.time()
        req = urllib.request.Request(UP + path, headers={"Accept": self.headers.get("Accept", "*/*"), "Accept-Encoding": "identity"})
        try:
            with urllib.request.urlopen(req, timeout=30) as r:
                body = r.read()
                status, ctype = r.status, r.headers.get("Content-Type", "application/octet-stream")
        except urllib.error.HTTPError as e:
            body, status, ctype = e.read(), e.code, "application/json"
        if path.endswith(".tgz"):
            stall = False
            with lock:
                if MATCH in path and not stalled["done"]:
                    stalled["done"] = True
                    stall = True
            self.send_response(status)
            self.send_header("Content-Type", ctype)
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            if stall:
                self.wfile.write(body[:512]); self.wfile.flush()
                time.sleep(STALL)
                self.wfile.write(body[512:])
            else:
                self.wfile.write(body)
            log.append(f"{time.time()-t0:6.2f}s {'STALLED ' if stall else ''}{path}")
            return
        # metadata: point tarball URLs at this server
        text = body.decode("utf-8", "replace").replace("https://registry.npmjs.org/", f"http://127.0.0.1:{PORT}/")
        out = text.encode()
        self.send_response(status)
        self.send_header("Content-Type", ctype)
        self.send_header("Content-Length", str(len(out)))
        self.end_headers()
        self.wfile.write(out)

class S(socketserver.ThreadingMixIn, http.server.HTTPServer):
    daemon_threads = True

if __name__ == "__main__":
    srv = S(("127.0.0.1", PORT), H)
    threading.Thread(target=srv.serve_forever, daemon=True).start()
    try:
        while True: time.sleep(1)
    except KeyboardInterrupt:
        print("\n".join(log))

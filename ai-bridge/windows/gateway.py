#!/usr/bin/env python3
"""Authenticated bounded-concurrency proxy for a local OpenAI-compatible llama-server."""
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.request import Request, urlopen
from urllib.error import HTTPError, URLError
import json, os, threading

HOST=os.getenv('AI_BRIDGE_HOST','0.0.0.0'); PORT=int(os.getenv('AI_BRIDGE_PORT','8787'))
BASE=os.getenv('LLAMA_BASE_URL','http://127.0.0.1:8080').rstrip('/')
TOKEN=os.getenv('AI_BRIDGE_TOKEN',''); MAX_BODY=int(os.getenv('AI_BRIDGE_MAX_BODY','65536'))
TIMEOUT=float(os.getenv('AI_BRIDGE_TIMEOUT','20')); LIMIT=max(1,int(os.getenv('AI_BRIDGE_MAX_CONCURRENCY','2')))
slots=threading.BoundedSemaphore(LIMIT)
class Handler(BaseHTTPRequestHandler):
    server_version='LoAAIBridge/0.1'
    def log_message(self,fmt,*args): print('%s - %s'%(self.client_address[0],fmt%args))
    def send_json(self,code,obj):
        data=json.dumps(obj).encode(); self.send_response(code); self.send_header('Content-Type','application/json'); self.send_header('Content-Length',str(len(data))); self.end_headers(); self.wfile.write(data)
    def do_GET(self):
        if self.path=='/health': self.send_json(200,{'ok':True,'upstream':BASE,'max_concurrency':LIMIT})
        else: self.send_json(404,{'error':'not_found'})
    def do_POST(self):
        if self.path!='/v1/chat/completions': return self.send_json(404,{'error':'not_found'})
        if not TOKEN or self.headers.get('Authorization')!='Bearer '+TOKEN: return self.send_json(401,{'error':'unauthorized'})
        try: n=int(self.headers.get('Content-Length','0'))
        except ValueError: return self.send_json(400,{'error':'invalid_content_length'})
        if n<=0 or n>MAX_BODY: return self.send_json(413,{'error':'body_size_out_of_range','max_bytes':MAX_BODY})
        raw=self.rfile.read(n)
        try:
            obj=json.loads(raw)
            if not isinstance(obj,dict) or not isinstance(obj.get('messages'),list): raise ValueError()
        except (json.JSONDecodeError,ValueError): return self.send_json(400,{'error':'expected_json_with_messages_array'})
        if not slots.acquire(False): return self.send_json(429,{'error':'inference_busy','retry_after_seconds':1})
        try:
            req=Request(BASE+'/v1/chat/completions',data=raw,headers={'Content-Type':'application/json'},method='POST')
            with urlopen(req,timeout=TIMEOUT) as upstream:
                payload=upstream.read(MAX_BODY*4); self.send_response(upstream.status); self.send_header('Content-Type',upstream.headers.get('Content-Type','application/json')); self.send_header('Content-Length',str(len(payload))); self.end_headers(); self.wfile.write(payload)
        except HTTPError as e: self.send_json(e.code,{'error':'upstream_http_error','status':e.code})
        except (URLError,TimeoutError,OSError) as e: self.send_json(502,{'error':'upstream_unavailable','detail':str(e)[:160]})
        finally: slots.release()
if __name__=='__main__':
    if not TOKEN: raise SystemExit('Set AI_BRIDGE_TOKEN to a long random secret before starting.')
    print(f'AI Bridge listening on {HOST}:{PORT}; upstream={BASE}; concurrency={LIMIT}')
    ThreadingHTTPServer((HOST,PORT),Handler).serve_forever()

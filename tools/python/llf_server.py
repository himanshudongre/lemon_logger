import http.server
import socketserver
import os
import json
import argparse
import sys
from urllib.parse import urlparse
import llf_dashboard
import llf_analyze

# Configuration
PORT = 8080
BUNDLES_DIR = "./llf_bundles"

class LemonHandler(http.server.SimpleHTTPRequestHandler):
    def do_GET(self):
        # Serve Dashboard at root
        if self.path == '/':
            self.send_response(200)
            self.send_header('Content-type', 'text/html')
            self.end_headers()
            html = llf_dashboard.get_dashboard_html(BUNDLES_DIR)
            self.wfile.write(html.encode('utf-8'))
            return
            
        # Serve Report HTML files and assets
        # map /b/report.html -> ./llf_bundles/b/report.html
        return http.server.SimpleHTTPRequestHandler.do_GET(self)

    def do_POST(self):
        if self.path == '/analyze':
            content_length = int(self.headers['Content-Length'])
            post_data = self.rfile.read(content_length)
            data = json.loads(post_data.decode('utf-8'))
            bundle_name = data.get('bundle')
            
            bundle_path = os.path.join(BUNDLES_DIR, bundle_name)
            if not os.path.exists(bundle_path):
                self.send_error(404, "Bundle not found")
                return

            print(f"⚡️ Triggering analysis for {bundle_name}...")
            
            try:
                # Load Config for credentials
                config = llf_analyze.load_config()
                api_key = config.get("api_key") or os.environ.get("LLF_API_KEY")
                provider_name = config.get("provider", "openai")
                model_name = config.get("model")
                
                # Instantiate Provider (reusing logic from analyze)
                # Ideally refactor llf_analyze to make this easier, but for now copying map or using dummy
                provider = None
                if provider_name == "openai": 
                    provider = llf_analyze.OpenAIProvider(api_key, model_name or "gpt-4o")
                elif provider_name == "gemini":
                    provider = llf_analyze.GeminiProvider(api_key, model_name or "gemini-1.5-flash")
                elif provider_name == "anthropic":
                    provider = llf_analyze.AnthropicProvider(api_key, model_name or "claude-3-haiku-20240307")
                elif provider_name == "ollama":
                    provider = llf_analyze.OllamaProvider(config.get("ollama_host"), model_name or "llama3")
                
                if not provider:
                    self.send_error(500, f"Provider {provider_name} not configured correctly. Check ~/.llf_config.json")
                    return

                # Run Analysis
                llf_analyze.analyze_bundle(bundle_path, provider, f"{provider_name}:{model_name}")
                
                self.send_response(200)
                self.end_headers()
                self.wfile.write(b"OK")
            except Exception as e:
                print(f"Analysis failed: {e}")
                self.send_error(500, str(e))
                return
        else:
            self.send_error(404)

class ReusableTCPServer(socketserver.TCPServer):
    allow_reuse_address = True

def run_server(port=PORT, bundles_dir=BUNDLES_DIR):
    global BUNDLES_DIR
    # Resolve to absolute path so it works regardless of chdir
    abs_bundles_dir = os.path.abspath(bundles_dir)
    BUNDLES_DIR = abs_bundles_dir
    
    if not os.path.exists(abs_bundles_dir):
        print(f"Error: Directory {abs_bundles_dir} does not exist.")
        return

    # Change CWD so SimpleHTTPRequestHandler serves relative to it
    os.chdir(abs_bundles_dir)
    
    # Try ports until one works
    max_attempts = 10
    for attempt in range(max_attempts):
        current_port = port + attempt
        try:
            with ReusableTCPServer(("", current_port), LemonHandler) as httpd:
                print(f"🍋 Lemon Dashboard Server running at http://localhost:{current_port}")
                print(f"📂 Serving bundles from: {abs_bundles_dir}")
                print("Press Ctrl+C to stop.")
                try:
                    httpd.serve_forever()
                except KeyboardInterrupt:
                    pass
                return # Exit after serving
        except OSError as e:
            if e.errno == 48: # Address in use
                print(f"⚠️  Port {current_port} in use, trying {current_port + 1}...")
                continue
            else:
                raise e
    
    print(f"❌ Could not find an open port after {max_attempts} attempts.")

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--port", type=int, default=8080)
    parser.add_argument("--dir", default="./llf_bundles")
    args = parser.parse_args()
    
    run_server(args.port, args.dir)

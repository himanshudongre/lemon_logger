import socket
import json
import time

def verify_log():
    payload = {
        "ts": int(time.time() * 1000),
        "lvl": "INFO",
        "msg": "Verification from Python",
        "lang": "python"
    }
    
    server_addr = ("127.0.0.1", 9000)
    
    try:
        print(f"Connecting to {server_addr}...")
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.connect(server_addr)
            data = json.dumps(payload) + "\n"
            s.sendall(data.encode('utf-8'))
            print("Sent log data.")
    except Exception as e:
        print(f"FAILED: {e}")
        exit(1)

if __name__ == "__main__":
    verify_log()

import socket
import sys

def start_server(host='127.0.0.1', port=9000):
    server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    
    try:
        server_socket.bind((host, port))
    except PermissionError:
        print(f"Error: Permission denied on {host}:{port}")
        return
        
    server_socket.listen(5)
    print(f"Listening on {host}:{port}...")

    try:
        while True:
            client_sock, address = server_socket.accept()
            print(f"Accepted connection from {address[0]}:{address[1]}")
            
            # Simple handler
            while True:
                data = client_sock.recv(4096)
                if not data:
                    break
                print(f"[RECV] {data.decode('utf-8')}", end='')
            
            client_sock.close()
            print("Connection closed")
            
    except KeyboardInterrupt:
        print("\nStopping server...")
    finally:
        server_socket.close()

if __name__ == "__main__":
    start_server()

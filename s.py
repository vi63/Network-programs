import socket
import threading

# List of connected clients
clients = []

# Broadcast function to send message to all clients
def broadcast(message, client):
    for c in clients:
        if c != client:
            try:
                c.send(message)
            except:
                clients.remove(c)
                c.close()

# Handle individual client communication
def handle_client(client):
    while True:
        try:
            msg = client.recv(1024)
            if msg:
                print(f"Message from {client.getpeername()}: {msg.decode()}")
                broadcast(msg, client)
            else:
                break  # Client disconnected
        except:
            break  # Handle client disconnection
    
    # Remove client from list and close socket
    if client in clients:
        clients.remove(client)
    client.close()

# Setup server
def start_server():
    server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    server.bind(('localhost', 12345))
    server.listen(5)
    print("Server started on port 12345")
    
    while True:
        client, addr = server.accept()
        print(f"New connection from {addr}")
        clients.append(client)
        threading.Thread(target=handle_client, args=(client,)).start()

# Start the server
start_server()


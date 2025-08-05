import socket
import threading

# Function to receive messages from the server
def receive_messages(client):
    while True:
        try:
            msg = client.recv(1024)
            if not msg:
                break  # Exit loop if server disconnects
            print(f"Message: {msg.decode()}")
        except:
            break  # Handle disconnection

    print("Disconnected from server.")
    client.close()

# Setup client
def start_client():
    client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    client.connect(('localhost', 12345))

    # Start receiving messages in a separate thread
    threading.Thread(target=receive_messages, args=(client,), daemon=True).start()

    while True:
        msg = input("Enter message: ")
        if msg.lower() == 'exit':
            client.close()
            break
        client.send(msg.encode())

# Start the client
start_client()


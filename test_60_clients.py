import socket

clients = []

for i in range(60):
    try:
        s = socket.create_connection(("127.0.0.1", 6000), timeout=3)
        clients.append(s)
        print(f"Client {i+1}: CONNECTED")
    except Exception as e:
        print(f"Client {i+1}: FAILED - {e}")

print(f"\nSuccessful connections: {len(clients)}/60")

input("\nPress Enter to disconnect all clients...")

for s in clients:
    s.close()

print("All test clients disconnected.")

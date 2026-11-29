import socket
import time

HOST = "127.0.0.1"
PORT = 8081
CLIENTS = 10

connections = []

try:
    for i in range(CLIENTS):
        s = socket.create_connection((HOST, PORT), timeout=3)
        s.sendall(
            f"GET / HTTP/1.1\r\nHost: localhost\r\nX-Test: {i}".encode()
        )
        connections.append(s)

    print(f"Opened {len(connections)} incomplete HTTP requests.")
    print("Holding connections for 8 seconds...")

    time.sleep(8)

finally:
    for s in connections:
        s.close()

    print("All test connections closed.")

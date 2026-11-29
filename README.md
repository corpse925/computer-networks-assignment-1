# Computer Networks Assignment 1

### C++ Client-Server Programming and Multi-Client Chat System

**Course:** Computer Networks  
**Institution:** Institute of Space Technology (IST), Islamabad  
**Repository:** `computer-networks-assignment-1`

---

## 1. Project Overview

This repository contains the implementation of Computer Networks Assignment 1. The project explores TCP client-server communication, socket programming, message framing, concurrent connections, HTTP communication, and multi-client chat systems using C++.

The implementations were developed and tested on Ubuntu Linux using C++17.

## 2. Group Members

- Faaiz Ahmed
- Mahrukh Khan
- Maryam Nadeem
- Zakaullah Khan

## 3. Technologies Used

- C++
- C++17
- TCP Socket Programming
- Linux / Ubuntu
- POSIX Threads (`pthread`)
- `select()` system call
- HTTP
- Python
- Git and GitHub

## 4. Project Structure

| File | Description |
|---|---|
| `daytime_server.cpp` | Daytime TCP server |
| `daytime_client.cpp` | Daytime TCP client |
| `daytime_server2.cpp` | Additional daytime server implementation |
| `daytime_client2.cpp` | Additional daytime client implementation |
| `echo_server.cpp` | TCP echo server |
| `echo_client.cpp` | TCP echo client |
| `web_server.cpp` | HTTP web server |
| `frame_server.cpp` | Message-framing server |
| `frame_client.cpp` | Message-framing client |
| `thread_server.cpp` | Multi-client threaded server |
| `select_server.cpp` | TCP server using `select()` |
| `chat_server.cpp` | Multi-client chat server |
| `chat_client.cpp` | Multi-client chat client |
| `net.hpp` | Portable socket utility header |
| `test_60_clients.py` | Client connection testing script |
| `screenshots/linux/` | 28 Linux screenshots documenting practical testing |

### Web Server Files

The `www/` directory contains:

- `index.html`
- `about.html`
- `style.css`

## 5. Compilation

The programs were compiled using `g++` with C++17 support.

General compilation command:

```bash
g++ -std=c++17 -Wall -Wextra -pthread -o program_name source_file.cpp
```

Example:

```bash
g++ -std=c++17 -Wall -Wextra -pthread -o echo_server echo_server.cpp
```

## 6. Running the Programs

Run each server in one terminal and its corresponding client in another.

| Program | Server Command | Client Command |
|---|---|---|
| Daytime | `./daytime_server 1313` | `./daytime_client 127.0.0.1 1313` |
| Echo | `./echo_server 5000` | `./echo_client 127.0.0.1 5000` |
| Frame | `./frame_server 5001` | `./frame_client 127.0.0.1 5001 one two three` |
| Web | `./web_server 8080 www` | Open `http://127.0.0.1:8080` in a browser |
| Thread | `./thread_server 5000` | Connect using a TCP client |
| Select | `./select_server 5000` | Connect using a TCP client |
| Chat | `./chat_server 6000` | `./chat_client 127.0.0.1 6000` |

## 7. Multi-Client Chat System

The multi-client chat system is a major component of this assignment.

The server uses the `select()` system call to manage multiple client connections without creating a separate server thread for each client. The client uses a receiver thread to display incoming messages while the user is typing.

### Implemented Features

- Supports up to 60 simultaneous client connections.
- Assigns default usernames such as `user1`, `user2`, and so on.
- Supports broadcasting messages to connected clients.
- Allows users to change their usernames using `/nick`.
- Displays connected users using `/who`.
- Allows users to disconnect using `/quit`.
- Displays join and leave notifications.
- Handles partial and merged message delivery.
- Displays incoming messages while a user is typing.

### Chat Commands

| Command | Function |
|---|---|
| `/nick NAME` | Change username |
| `/who` | List connected users |
| `/quit` | Leave the chat |

## 8. Testing and Verification

The implementations were tested on Ubuntu Linux.

Testing included:

- Establishing TCP connections between clients and servers.
- Verifying daytime and echo communication.
- Testing HTTP responses through a web browser.
- Testing message framing and data transmission.
- Connecting multiple clients to the threaded server.
- Testing concurrent client connections with the `select()` server.
- Testing chat broadcasting and username management.
- Verifying the 60-client connection limit.

A Python test script, `test_60_clients.py`, is also included for connection testing.

## 9. Assignment Report

The detailed assignment report, including implementation explanations, testing results, and screenshots, is available in:

`Computer_Networks_Assignment_1_Report_IST.pdf`

## 10. Development Environment

- Operating System: Ubuntu Linux
- Compiler: GNU G++
- Language Standard: C++17
- Version Control: Git
- Hosting Platform: GitHub

## 11. Repository

**GitHub:** https://github.com/corpse925/computer-networks-assignment-1

## Screenshot Evidence

The `screenshots/linux/` directory contains 28 screenshots documenting the practical execution and testing of the networking programs on Ubuntu Linux.

The screenshots demonstrate TCP client-server communication, HTTP requests, message framing, multithreading, and multi-client chat functionality.
---

*Institute of Space Technology (IST) — Computer Networks Assignment 1*

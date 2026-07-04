# TCP Client-Server in C++

A simple TCP client-server implementation in C++ using Linux socket programming.

## Concepts Covered

- TCP socket creation
- Server: bind, listen, accept
- Client: connect
- send() and recv() for data exchange
- TCP 3-way handshake flow
- Clean socket shutdown

---

## TCP Flow

```
Client                          Server
socket()                        socket()
                                bind()
                                listen()
connect() ──── SYN ────────────▶ accept()
         ◀─── SYN-ACK ──────────
         ──── ACK ─────────────▶
send()   ──── data ────────────▶ recv()
recv()   ◀─── response ─────── send()
close()                         close()
```

---

## Key Concepts

| Concept | Details |
|---------|---------|
| `AF_INET` | IPv4 address family |
| `SOCK_STREAM` | TCP — reliable, ordered, connection-based |
| `SOCK_DGRAM` | UDP — connectionless, fast, no guarantee |
| `htons()` | Host TO Network Short — port byte order conversion |
| `inet_pton()` | Presentation TO Network — IP string to binary |
| `INADDR_ANY` | Listen on all network interfaces |
| `127.0.0.1` | Localhost — loopback, this machine itself |
| backlog | Max clients queued waiting for accept() |
| file descriptor | Integer handle representing the socket |

---

## Server vs Client Difference

| Step | Server | Client |
|------|--------|--------|
| Setup | socket → bind → listen → accept | socket → connect |
| Data | recv() first, then send() | send() first, then recv() |
| IP | INADDR_ANY — any interface | specific IP via inet_pton() |
| Port | Fixed — 8080 | OS assigns random port automatically |

---

## Server — tcp_server.cpp

### What it does
1. Creates a TCP socket
2. Binds to port 8080 on all interfaces
3. Listens with a backlog of 5
4. Accepts one client connection — 3-way handshake happens here
5. Receives message from client
6. Sends acknowledgement back
7. Closes both sockets cleanly

### Key Functions

| Function | Purpose |
|----------|---------|
| `socket(AF_INET, SOCK_STREAM, 0)` | Create TCP IPv4 socket |
| `bind()` | Attach socket to port 8080 |
| `listen(socket, 5)` | Open door, queue up to 5 clients |
| `accept()` | Block and wait for client, complete 3-way handshake |
| `recv()` | Receive data from client into buffer |
| `send()` | Send response back to client |
| `close()` | Close client socket then server socket |

### Important Notes

- `sockaddr_in` — struct that holds IP address and port configuration
- `memset(&server_address, 0x0, sizeof(server_address))` — zero out struct before use, avoid garbage values
- `htons(8080)` — converts port to network byte order (big endian). Network always uses big endian
- `INADDR_ANY` — accept connections on any network interface on this machine
- `(sockaddr*)&server_address` — cast to generic pointer because bind() works with both IPv4 and IPv6
- After accept() there are two sockets — `server_socket` keeps listening, `client_socket` is dedicated to this client
- Always close `client_socket` first, then `server_socket`

---

## Client — tcp_client.cpp

### What it does
1. Creates a TCP socket
2. Configures server IP and port to connect to
3. Connects to server — TCP 3-way handshake happens here
4. Sends message to server
5. Receives acknowledgement from server
6. Closes socket

### Key Functions

| Function | Purpose |
|----------|---------|
| `socket(AF_INET, SOCK_STREAM, 0)` | Create TCP IPv4 socket |
| `inet_pton()` | Convert IP string to binary format |
| `connect()` | Initiate TCP 3-way handshake with server |
| `send()` | Send message to server |
| `recv()` | Receive response from server |
| `close()` | Close socket cleanly |

### Important Notes

- `arpa/inet.h` — provides `inet_pton()`
- `inet_pton()` — Presentation TO Network — converts `"127.0.0.1"` to binary. Same concept as `htons()` but for IP addresses
- `127.0.0.1` — localhost, always means this machine itself. Replace with actual device IP like `169.254.12.5` to connect to a real ECU
- No `bind()` needed on client — OS assigns a random available port automatically

---

## How to Compile and Run

```bash
# Compile
g++ tcp_server.cpp -o tcp_server
g++ tcp_client.cpp -o tcp_client

# Terminal 1 — start server first
./tcp_server

# Terminal 2 — run client
./tcp_client
```

---

## Test Without Client — Using Netcat

```bash
# Terminal 1 — start server
./tcp_server

# Terminal 2 — connect using netcat
nc 127.0.0.1 8080
# type a message and press Enter
```
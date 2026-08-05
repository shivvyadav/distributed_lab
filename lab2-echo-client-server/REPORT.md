# Lab 2 — Echo Client–Server Application (Sockets)

## 1. Title
Echo Client–Server Application using Sockets

## 2. Objective
To implement a concurrent TCP echo client–server application using sockets.

## 3. Theory
A socket is an endpoint for network communication. In a TCP echo application, the server listens on a port and accepts client connections. The client connects, sends a message, and the server returns the same message. Using fork, the server can handle more than one client at a time.

### 3.1 Sockets
A socket is an endpoint that lets two programs exchange data over a network. Both the client and the server create a socket before communication starts.

### 3.2 TCP client–server model
TCP provides a reliable connection. The server binds to a port and waits for clients, while the client connects to that server using its IP address and port number.

### 3.3 Echo communication
In an echo service, the client sends a string to the server. The server reads the data and sends back the same string, which the client then displays.

### 3.4 Concurrent server
A concurrent server uses fork to create a child process for each connected client. This allows the parent process to keep accepting new clients while existing ones are served.

## 4. Observation
When the client sent a string to the server, the server accepted the connection and returned the same string. The client displayed the echoed message, which matched what was sent.

## 5. Conclusion
The lab showed that TCP sockets can be used for reliable client–server message exchange in a distributed setting.

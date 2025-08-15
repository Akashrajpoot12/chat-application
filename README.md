# C++ Console Chat Application

A real-time, console-based chat application built in C++ that allows multiple users to communicate over a local network. The application consists of a server program and client programs that can connect to it.

## Features

- **Real-time messaging** between server and clients
- **Multiple client support** using multithreading
- **Cross-platform compatibility** (Windows and Linux)
- **Username identification** for each participant
- **Clean console interface** with formatted message display
- **Graceful connection handling** with proper error management
- **Easy-to-use command interface**

## Project Structure

```
ChatApp/
├── server.cpp      # Server-side implementation
├── client.cpp      # Client-side implementation
├── Makefile        # Build configuration
└── README.md       # This documentation
```

## Prerequisites

### Windows
- **Compiler**: MinGW-w64, Visual Studio, or any C++11 compatible compiler
- **Libraries**: Windows Sockets (Winsock2) - included with Windows

### Linux/Unix
- **Compiler**: GCC 4.8+ or Clang 3.3+
- **Libraries**: pthread (usually included with system)

## Compilation

### Using Makefile (Recommended)

1. **Build both programs:**
   ```bash
   make all
   ```

2. **Build server only:**
   ```bash
   make server
   ```

3. **Build client only:**
   ```bash
   make client
   ```

4. **Clean build artifacts:**
   ```bash
   make clean
   ```

### Manual Compilation

#### Windows
```bash
# Server
g++ -std=c++11 -Wall -Wextra -O2 -o server.exe server.cpp -lws2_32

# Client
g++ -std=c++11 -Wall -Wextra -O2 -o client.exe client.cpp -lws2_32
```

#### Linux/Unix
```bash
# Server
g++ -std=c++11 -Wall -Wextra -O2 -o server server.cpp -lpthread

# Client
g++ -std=c++11 -Wall -Wextra -O2 -o client client.cpp -lpthread
```

## Usage

### Starting the Server

1. **Default port (5000):**
   ```bash
   ./server
   # or
   ./server.exe  # Windows
   ```

2. **Custom port:**
   ```bash
   ./server 8080
   ```

The server will display:
```
=== C++ Chat Server ===
Usage: Type messages to broadcast to all clients
Type 'exit' to stop the server
=======================
Server started on port 5000
Waiting for connections...
```

### Connecting Clients

1. **Connect to localhost (default):**
   ```bash
   ./client
   # or
   ./client.exe  # Windows
   ```

2. **Connect to specific server:**
   ```bash
   ./client 192.168.1.100 5000
   ```

3. **Connect to specific server and port:**
   ```bash
   ./client 192.168.1.100 8080
   ```

The client will prompt for a username and display:
```
=== C++ Chat Client ===
Enter your username: Alice
Connecting to 127.0.0.1:5000 as Alice
Type 'exit' to disconnect
=======================
Connected to server at 127.0.0.1:5000
```

## Example Chat Session

### Server Console
```
=== C++ Chat Server ===
Usage: Type messages to broadcast to all clients
Type 'exit' to stop the server
=======================
Server started on port 5000
Waiting for connections...
New connection from 127.0.0.1:54321
[Alice] joined the chat
[Alice]: Hello, everyone!
[You]: Welcome to the chat, Alice!
[Bob] joined the chat
[Bob]: Hi there!
[Alice]: Nice to meet you, Bob!
```

### Client Console (Alice)
```
=== C++ Chat Client ===
Enter your username: Alice
Connecting to 127.0.0.1:5000 as Alice
Type 'exit' to disconnect
=======================
Connected to server at 127.0.0.1:5000
[You]: Hello, everyone!
[Server]: Welcome to the chat, Alice!
[Bob]: Hi there!
[You]: Nice to meet you, Bob!
```

## Technical Details

### Architecture
- **Server**: Multithreaded server that accepts multiple client connections
- **Client**: Single-threaded client with separate threads for sending and receiving
- **Protocol**: TCP/IP socket communication
- **Threading**: Uses `std::thread` for concurrent operations

### Key Components

#### Server (`server.cpp`)
- `ChatServer` class manages all server operations
- `acceptConnections()` thread handles new client connections
- `handleClient()` threads manage individual client communication
- `broadcastMessage()` sends messages to all connected clients
- `handleServerInput()` processes server user input

#### Client (`client.cpp`)
- `ChatClient` class manages client operations
- `receiveMessages()` thread handles incoming messages
- `sendMessages()` thread handles outgoing messages
- Automatic username transmission on connection

### Error Handling
- Socket creation failures
- Connection timeouts
- Network disconnections
- Invalid IP addresses
- Port binding issues

### Network Protocol
- **Transport**: TCP (reliable, ordered delivery)
- **Port**: Configurable (default: 5000)
- **Message Format**: `[Username]: Message`
- **Special Commands**: `exit` to disconnect

## Troubleshooting

### Common Issues

1. **"Bind failed" error:**
   - Port is already in use
   - Solution: Use a different port or stop the existing service

2. **"Connection failed" error:**
   - Server is not running
   - Wrong IP address or port
   - Firewall blocking connection

3. **"Permission denied" error (Linux):**
   - Port requires elevated privileges
   - Solution: Use port > 1024 or run with sudo

4. **Compilation errors:**
   - Ensure C++11 support is enabled
   - Check that required libraries are installed

### Network Configuration

#### Local Network Usage
1. Find your server's IP address:
   - **Windows**: `ipconfig`
   - **Linux**: `ifconfig` or `ip addr`

2. Configure firewall to allow connections on the chosen port

3. Connect clients using the server's IP address:
   ```bash
   ./client 192.168.1.100 5000
   ```

## Development

### Adding Features
The modular design makes it easy to extend:

- **Encryption**: Add encryption/decryption in message handling
- **File Transfer**: Implement file sharing capabilities
- **Chat History**: Add message logging to files
- **GUI**: Create graphical interface using Qt or similar
- **Web Interface**: Add HTTP server for web-based access

### Code Structure
- Platform-independent socket handling with preprocessor directives
- RAII principles for resource management
- Thread-safe operations with mutex protection
- Clean separation of concerns between server and client

## License

This project is open source and available under the MIT License.

## Contributing

Feel free to submit issues, feature requests, or pull requests to improve the application.

---

**Happy Chatting!** 🚀

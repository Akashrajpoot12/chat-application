# How to Use the C++ Chat Application

## Quick Start Guide

### Step 1: Start the Server
1. **Double-click** `run_server.bat` 
   - OR open Command Prompt and run: `server_simple.exe 5000`

2. You should see:
   ```
   === C++ Chat Server ===
   Usage: Type messages to broadcast to all clients
   Type 'exit' to stop the server
   =======================
   Server started on port 5000
   Waiting for connections...
   ```

### Step 2: Start a Client
1. **Double-click** `run_client.bat`
   - OR open Command Prompt and run: `client_simple.exe 127.0.0.1 5000`

2. Enter your username when prompted

3. You should see:
   ```
   === C++ Chat Client ===
   Enter your username: YourName
   Connecting to 127.0.0.1:5000 as YourName
   Type 'exit' to disconnect
   =======================
   Connected to server at 127.0.0.1:5000
   ```

### Step 3: Start Chatting!
- **Type messages** and press Enter to send
- **Type 'exit'** to disconnect
- **Multiple clients** can connect to the same server

## Example Chat Session

### Server Console:
```
=== C++ Chat Server ===
Server started on port 5000
Waiting for connections...
New connection from 127.0.0.1:54321
[Alice] joined the chat
[Alice]: Hello everyone!
[You]: Welcome Alice!
[Bob] joined the chat
[Bob]: Hi there!
[Alice]: Nice to meet you Bob!
```

### Client Console (Alice):
```
=== C++ Chat Client ===
Connected to server at 127.0.0.1:5000
[You]: Hello everyone!
[Server]: Welcome Alice!
[Bob]: Hi there!
[You]: Nice to meet you Bob!
```

## Network Usage

### Local Network (Multiple Computers)
1. **Find your server's IP address:**
   - Open Command Prompt and type: `ipconfig`
   - Look for "IPv4 Address" (e.g., 192.168.1.100)

2. **Start server on the host computer:**
   ```
   server_simple.exe 5000
   ```

3. **Connect clients from other computers:**
   ```
   client_simple.exe 192.168.1.100 5000
   ```

### Custom Port
- **Server:** `server_simple.exe 8080`
- **Client:** `client_simple.exe 127.0.0.1 8080`

## Troubleshooting

### Common Issues:

1. **"Bind failed" error:**
   - Port is already in use
   - Try a different port: `server_simple.exe 8080`

2. **"Connection failed" error:**
   - Server is not running
   - Check IP address and port
   - Windows Firewall might be blocking

3. **"Permission denied" error:**
   - Try running as Administrator

4. **Programs not found:**
   - Make sure you're in the correct directory
   - Check that `server_simple.exe` and `client_simple.exe` exist

### Windows Firewall
If clients can't connect from other computers:
1. Open Windows Defender Firewall
2. Allow `server_simple.exe` through the firewall
3. Or temporarily disable firewall for testing

## Commands Summary

| Action | Command |
|--------|---------|
| Start server (default port) | `server_simple.exe` |
| Start server (custom port) | `server_simple.exe 8080` |
| Connect client (localhost) | `client_simple.exe` |
| Connect client (specific IP) | `client_simple.exe 192.168.1.100 5000` |
| Disconnect | Type `exit` |

## Files in the Project

- `server_simple.cpp` - Server source code
- `client_simple.cpp` - Client source code  
- `server_simple.exe` - Compiled server
- `client_simple.exe` - Compiled client
- `run_server.bat` - Easy server launcher
- `run_client.bat` - Easy client launcher
- `README.md` - Detailed documentation
- `HOW_TO_USE.md` - This quick guide

## Features

✅ **Real-time messaging** between server and clients  
✅ **Multiple client support**  
✅ **Username identification**  
✅ **Cross-platform compatibility**  
✅ **Clean console interface**  
✅ **Graceful connection handling**  
✅ **Easy-to-use commands**  

---

**Happy Chatting!** 🚀

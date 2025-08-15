# C++ Chat Application Makefile
# Supports both Windows and Linux compilation

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2

# Platform detection
ifeq ($(OS),Windows_NT)
    # Windows settings
    SERVER_TARGET = server.exe
    CLIENT_TARGET = client.exe
    LIBS = -lws2_32
    PLATFORM = Windows
else
    # Linux/Unix settings
    SERVER_TARGET = server
    CLIENT_TARGET = client
    LIBS = -lpthread
    PLATFORM = Linux
endif

# Source files
SERVER_SRC = server.cpp
CLIENT_SRC = client.cpp

# Default target
all: $(SERVER_TARGET) $(CLIENT_TARGET)

# Build server
$(SERVER_TARGET): $(SERVER_SRC)
	@echo "Building server for $(PLATFORM)..."
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIBS)
	@echo "Server built successfully: $@"

# Build client
$(CLIENT_TARGET): $(CLIENT_SRC)
	@echo "Building client for $(PLATFORM)..."
	$(CXX) $(CXXFLAGS) -o $@ $< $(LIBS)
	@echo "Client built successfully: $@"

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(SERVER_TARGET) $(CLIENT_TARGET)
	@echo "Clean complete"

# Run server (default port 5000)
run-server: $(SERVER_TARGET)
	@echo "Starting server on port 5000..."
	./$(SERVER_TARGET) 5000

# Run client (default localhost:5000)
run-client: $(CLIENT_TARGET)
	@echo "Starting client connecting to localhost:5000..."
	./$(CLIENT_TARGET) 127.0.0.1 5000

# Help target
help:
	@echo "C++ Chat Application Makefile"
	@echo "============================="
	@echo "Available targets:"
	@echo "  all          - Build both server and client"
	@echo "  server       - Build server only"
	@echo "  client       - Build client only"
	@echo "  clean        - Remove build artifacts"
	@echo "  run-server   - Build and run server on port 5000"
	@echo "  run-client   - Build and run client connecting to localhost:5000"
	@echo "  help         - Show this help message"
	@echo ""
	@echo "Usage examples:"
	@echo "  make all                    # Build both programs"
	@echo "  make run-server             # Start server"
	@echo "  make run-client             # Start client"
	@echo "  ./server 5000               # Run server on specific port"
	@echo "  ./client 192.168.1.100 5000 # Connect to specific server"

# Phony targets
.PHONY: all clean run-server run-client help

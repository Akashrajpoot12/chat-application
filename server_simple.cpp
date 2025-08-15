#include <iostream>
#include <string>
#include <vector>
#include <cstring>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <windows.h>
    #pragma comment(lib, "ws2_32.lib")
    #define SOCKET_ERROR_CODE WSAGetLastError()
    #define CLOSE_SOCKET closesocket
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <errno.h>
    #include <pthread.h>
    #define SOCKET_ERROR_CODE errno
    #define CLOSE_SOCKET close
    #define SOCKET int
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
#endif

class ChatServer {
private:
    SOCKET serverSocket;
    std::vector<SOCKET> clientSockets;
    std::vector<std::string> clientUsernames;
    bool running;
    int port;
    
    #ifdef _WIN32
    CRITICAL_SECTION clientsMutex;
    #else
    pthread_mutex_t clientsMutex;
    #endif

public:
    ChatServer(int port) : port(port), running(true) {
        #ifdef _WIN32
        // Initialize Winsock
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            std::cerr << "WSAStartup failed" << std::endl;
            exit(1);
        }
        InitializeCriticalSection(&clientsMutex);
        #else
        pthread_mutex_init(&clientsMutex, NULL);
        #endif
    }

    ~ChatServer() {
        stop();
        #ifdef _WIN32
        DeleteCriticalSection(&clientsMutex);
        WSACleanup();
        #else
        pthread_mutex_destroy(&clientsMutex);
        #endif
    }

    bool initialize() {
        // Create socket
        serverSocket = socket(AF_INET, SOCK_STREAM, 0);
        if (serverSocket == INVALID_SOCKET) {
            std::cerr << "Failed to create socket. Error: " << SOCKET_ERROR_CODE << std::endl;
            return false;
        }

        // Set socket options to reuse address
        int opt = 1;
        if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, 
                       #ifdef _WIN32
                       (char*)&opt,
                       #else
                       &opt,
                       #endif
                       sizeof(opt)) < 0) {
            std::cerr << "setsockopt failed" << std::endl;
            return false;
        }

        // Bind socket
        struct sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(port);

        if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            std::cerr << "Bind failed. Error: " << SOCKET_ERROR_CODE << std::endl;
            return false;
        }

        // Listen for connections
        if (listen(serverSocket, 5) < 0) {
            std::cerr << "Listen failed. Error: " << SOCKET_ERROR_CODE << std::endl;
            return false;
        }

        std::cout << "Server started on port " << port << std::endl;
        std::cout << "Waiting for connections..." << std::endl;
        return true;
    }

    void run() {
        // Start thread for accepting new connections
        #ifdef _WIN32
        HANDLE acceptThread = CreateThread(NULL, 0, AcceptConnectionsThread, this, 0, NULL);
        #else
        pthread_t acceptThread;
        pthread_create(&acceptThread, NULL, AcceptConnectionsThread, this);
        #endif
        
        // Main thread for server input
        handleServerInput();
        
        #ifdef _WIN32
        WaitForSingleObject(acceptThread, INFINITE);
        CloseHandle(acceptThread);
        #else
        pthread_join(acceptThread, NULL);
        #endif
    }

private:
    #ifdef _WIN32
    static DWORD WINAPI AcceptConnectionsThread(LPVOID lpParam) {
        ChatServer* server = (ChatServer*)lpParam;
        server->acceptConnections();
        return 0;
    }
    
    static DWORD WINAPI HandleClientThread(LPVOID lpParam) {
        ClientThreadData* data = (ClientThreadData*)lpParam;
        ChatServer* server = data->server;
        SOCKET clientSocket = data->clientSocket;
        int clientIndex = data->clientIndex;
        delete data;
        server->handleClient(clientSocket, clientIndex);
        return 0;
    }
    #else
    static void* AcceptConnectionsThread(void* arg) {
        ChatServer* server = (ChatServer*)arg;
        server->acceptConnections();
        return NULL;
    }
    
    static void* HandleClientThread(void* arg) {
        ClientThreadData* data = (ClientThreadData*)arg;
        ChatServer* server = data->server;
        SOCKET clientSocket = data->clientSocket;
        int clientIndex = data->clientIndex;
        delete data;
        server->handleClient(clientSocket, clientIndex);
        return NULL;
    }
    #endif

    struct ClientThreadData {
        ChatServer* server;
        SOCKET clientSocket;
        int clientIndex;
    };

    void acceptConnections() {
        while (running) {
            struct sockaddr_in clientAddr;
            socklen_t clientAddrLen = sizeof(clientAddr);
            
            SOCKET clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientAddrLen);
            if (clientSocket == INVALID_SOCKET) {
                if (running) {
                    std::cerr << "Accept failed. Error: " << SOCKET_ERROR_CODE << std::endl;
                }
                continue;
            }

            // Get client IP address
            char clientIP[16];
            sprintf(clientIP, "%d.%d.%d.%d", 
                (clientAddr.sin_addr.s_addr & 0xFF),
                ((clientAddr.sin_addr.s_addr >> 8) & 0xFF),
                ((clientAddr.sin_addr.s_addr >> 16) & 0xFF),
                ((clientAddr.sin_addr.s_addr >> 24) & 0xFF));
            
            std::cout << "New connection from " << clientIP << ":" << ntohs(clientAddr.sin_port) << std::endl;

            // Add client to list
            #ifdef _WIN32
            EnterCriticalSection(&clientsMutex);
            #else
            pthread_mutex_lock(&clientsMutex);
            #endif
            
            clientSockets.push_back(clientSocket);
            clientUsernames.push_back("Client" + std::to_string(clientSockets.size()));
            int clientIndex = clientSockets.size() - 1;
            
            #ifdef _WIN32
            LeaveCriticalSection(&clientsMutex);
            #else
            pthread_mutex_unlock(&clientsMutex);
            #endif

            // Start thread to handle this client
            ClientThreadData* data = new ClientThreadData;
            data->server = this;
            data->clientSocket = clientSocket;
            data->clientIndex = clientIndex;
            
            #ifdef _WIN32
            CreateThread(NULL, 0, HandleClientThread, data, 0, NULL);
            #else
            pthread_t clientThread;
            pthread_create(&clientThread, NULL, HandleClientThread, data);
            pthread_detach(clientThread);
            #endif
        }
    }

    void handleClient(SOCKET clientSocket, int clientIndex) {
        char buffer[1024];
        std::string username;

        // Get username from client
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
        if (bytesReceived > 0) {
            buffer[bytesReceived] = '\0';
            username = std::string(buffer);
            
            // Update username in list
            #ifdef _WIN32
            EnterCriticalSection(&clientsMutex);
            #else
            pthread_mutex_lock(&clientsMutex);
            #endif
            
            if (clientIndex < (int)clientUsernames.size()) {
                clientUsernames[clientIndex] = username;
            }
            
            #ifdef _WIN32
            LeaveCriticalSection(&clientsMutex);
            #else
            pthread_mutex_unlock(&clientsMutex);
            #endif
            
            std::cout << "[" << username << "] joined the chat" << std::endl;
            broadcastMessage("Server", username + " joined the chat", clientSocket);
        }

        // Handle client messages
        while (running) {
            bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
            if (bytesReceived <= 0) {
                break;
            }
            
            buffer[bytesReceived] = '\0';
            std::string message = std::string(buffer);
            
            if (message == "exit") {
                break;
            }
            
            std::cout << "[" << username << "]: " << message << std::endl;
            broadcastMessage(username, message, clientSocket);
        }

        // Client disconnected
        std::cout << "[" << username << "] disconnected" << std::endl;
        broadcastMessage("Server", username + " left the chat", clientSocket);
        
        // Remove client from list
        #ifdef _WIN32
        EnterCriticalSection(&clientsMutex);
        #else
        pthread_mutex_lock(&clientsMutex);
        #endif
        
        if (clientIndex < (int)clientSockets.size()) {
            clientSockets.erase(clientSockets.begin() + clientIndex);
            clientUsernames.erase(clientUsernames.begin() + clientIndex);
        }
        
        #ifdef _WIN32
        LeaveCriticalSection(&clientsMutex);
        #else
        pthread_mutex_unlock(&clientsMutex);
        #endif
        
        CLOSE_SOCKET(clientSocket);
    }

    void broadcastMessage(const std::string& sender, const std::string& message, SOCKET excludeSocket = INVALID_SOCKET) {
        std::string fullMessage = "[" + sender + "]: " + message;
        
        #ifdef _WIN32
        EnterCriticalSection(&clientsMutex);
        #else
        pthread_mutex_lock(&clientsMutex);
        #endif
        
        for (size_t i = 0; i < clientSockets.size(); i++) {
            if (clientSockets[i] != excludeSocket) {
                send(clientSockets[i], fullMessage.c_str(), fullMessage.length(), 0);
            }
        }
        
        #ifdef _WIN32
        LeaveCriticalSection(&clientsMutex);
        #else
        pthread_mutex_unlock(&clientsMutex);
        #endif
    }

    void handleServerInput() {
        std::string input;
        while (running) {
            std::getline(std::cin, input);
            
            if (input == "exit") {
                running = false;
                break;
            }
            
            if (!input.empty()) {
                std::cout << "[You]: " << input << std::endl;
                broadcastMessage("Server", input);
            }
        }
    }

    void stop() {
        running = false;
        
        // Close all client sockets
        #ifdef _WIN32
        EnterCriticalSection(&clientsMutex);
        #else
        pthread_mutex_lock(&clientsMutex);
        #endif
        
        for (size_t i = 0; i < clientSockets.size(); i++) {
            CLOSE_SOCKET(clientSockets[i]);
        }
        clientSockets.clear();
        clientUsernames.clear();
        
        #ifdef _WIN32
        LeaveCriticalSection(&clientsMutex);
        #else
        pthread_mutex_unlock(&clientsMutex);
        #endif
        
        // Close server socket
        if (serverSocket != INVALID_SOCKET) {
            CLOSE_SOCKET(serverSocket);
        }
        
        std::cout << "Server stopped" << std::endl;
    }
};

int main(int argc, char* argv[]) {
    int port = 5000; // Default port
    
    if (argc > 1) {
        port = std::stoi(argv[1]);
    }
    
    std::cout << "=== C++ Chat Server ===" << std::endl;
    std::cout << "Usage: Type messages to broadcast to all clients" << std::endl;
    std::cout << "Type 'exit' to stop the server" << std::endl;
    std::cout << "=======================" << std::endl;
    
    ChatServer server(port);
    
    if (!server.initialize()) {
        std::cerr << "Failed to initialize server" << std::endl;
        return 1;
    }
    
    server.run();
    
    return 0;
}

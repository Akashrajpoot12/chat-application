#include <iostream>
#include <string>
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

class ChatClient {
private:
    SOCKET clientSocket;
    std::string serverIP;
    int serverPort;
    std::string username;
    bool running;
    bool connected;

public:
    ChatClient(const std::string& ip, int port) 
        : serverIP(ip), serverPort(port), running(true), connected(false) {
        #ifdef _WIN32
        // Initialize Winsock
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            std::cerr << "WSAStartup failed" << std::endl;
            exit(1);
        }
        #endif
    }

    ~ChatClient() {
        disconnect();
        #ifdef _WIN32
        WSACleanup();
        #endif
    }

    bool connect() {
        // Create socket
        clientSocket = socket(AF_INET, SOCK_STREAM, 0);
        if (clientSocket == INVALID_SOCKET) {
            std::cerr << "Failed to create socket. Error: " << SOCKET_ERROR_CODE << std::endl;
            return false;
        }

        // Set up server address
        struct sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(serverPort);
        
        // Parse IP address manually
        if (serverIP == "127.0.0.1" || serverIP == "localhost") {
            serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        } else {
            serverAddr.sin_addr.s_addr = inet_addr(serverIP.c_str());
        }
        
        if (serverAddr.sin_addr.s_addr == INADDR_NONE) {
            std::cerr << "Invalid address/Address not supported" << std::endl;
            return false;
        }

        // Connect to server
        if (::connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            std::cerr << "Connection failed. Error: " << SOCKET_ERROR_CODE << std::endl;
            return false;
        }

        connected = true;
        std::cout << "Connected to server at " << serverIP << ":" << serverPort << std::endl;
        
        // Send username to server
        if (!sendMessage(username)) {
            std::cerr << "Failed to send username" << std::endl;
            return false;
        }

        return true;
    }

    void run() {
        if (!connected) {
            std::cerr << "Not connected to server" << std::endl;
            return;
        }

        // Start thread for receiving messages
        #ifdef _WIN32
        HANDLE receiveThread = CreateThread(NULL, 0, ReceiveMessagesThread, this, 0, NULL);
        #else
        pthread_t receiveThread;
        pthread_create(&receiveThread, NULL, ReceiveMessagesThread, this);
        #endif
        
        // Main thread for sending messages
        sendMessages();
        
        #ifdef _WIN32
        WaitForSingleObject(receiveThread, INFINITE);
        CloseHandle(receiveThread);
        #else
        pthread_join(receiveThread, NULL);
        #endif
    }

private:
    #ifdef _WIN32
    static DWORD WINAPI ReceiveMessagesThread(LPVOID lpParam) {
        ChatClient* client = (ChatClient*)lpParam;
        client->receiveMessages();
        return 0;
    }
    #else
    static void* ReceiveMessagesThread(void* arg) {
        ChatClient* client = (ChatClient*)arg;
        client->receiveMessages();
        return NULL;
    }
    #endif

    void receiveMessages() {
        char buffer[1024];
        
        while (running && connected) {
            int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
            if (bytesReceived <= 0) {
                if (running) {
                    std::cout << "Disconnected from server" << std::endl;
                }
                connected = false;
                break;
            }
            
            buffer[bytesReceived] = '\0';
            std::cout << buffer << std::endl;
        }
    }

    void sendMessages() {
        std::string input;
        
        while (running && connected) {
            std::getline(std::cin, input);
            
            if (input == "exit") {
                running = false;
                break;
            }
            
            if (!input.empty()) {
                std::cout << "[You]: " << input << std::endl;
                if (!sendMessage(input)) {
                    std::cerr << "Failed to send message" << std::endl;
                    break;
                }
            }
        }
    }

    bool sendMessage(const std::string& message) {
        if (!connected) {
            return false;
        }
        
        int bytesSent = send(clientSocket, message.c_str(), message.length(), 0);
        return bytesSent > 0;
    }

    void disconnect() {
        running = false;
        connected = false;
        
        if (clientSocket != INVALID_SOCKET) {
            CLOSE_SOCKET(clientSocket);
            clientSocket = INVALID_SOCKET;
        }
    }

public:
    void setUsername(const std::string& name) {
        username = name;
    }
};

int main(int argc, char* argv[]) {
    std::string serverIP = "127.0.0.1"; // Default to localhost
    int serverPort = 5000; // Default port
    std::string username;
    
    // Parse command line arguments
    if (argc >= 2) {
        serverIP = argv[1];
    }
    if (argc >= 3) {
        serverPort = std::stoi(argv[2]);
    }
    
    std::cout << "=== C++ Chat Client ===" << std::endl;
    
    // Get username
    std::cout << "Enter your username: ";
    std::getline(std::cin, username);
    
    if (username.empty()) {
        username = "Anonymous";
    }
    
    std::cout << "Connecting to " << serverIP << ":" << serverPort << " as " << username << std::endl;
    std::cout << "Type 'exit' to disconnect" << std::endl;
    std::cout << "=======================" << std::endl;
    
    ChatClient client(serverIP, serverPort);
    client.setUsername(username);
    
    if (!client.connect()) {
        std::cerr << "Failed to connect to server" << std::endl;
        return 1;
    }
    
    client.run();
    
    return 0;
}

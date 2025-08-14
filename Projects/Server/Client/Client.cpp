#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <iostream>
#include <thread>
#include <string>
#include <mutex>
#pragma comment(lib, "ws2_32.lib") // Link with the Winsock library

#define SERVER_IP "127.0.0.1"
#define PORT 8080

std::mutex consoleMutex; // Mutex for console synchronization

// Function to handle receiving messages from the server
void receiveMessages(SOCKET clientSocket, bool& isRunning) {
    char buffer[1024];
    while (isRunning) {
        memset(buffer, 0, sizeof(buffer)); // Clear buffer

        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesReceived > 0) {
            std::lock_guard<std::mutex> lock(consoleMutex);
            std::cout << "Server: " << buffer << std::endl;

            if (strcmp(buffer, "exit") == 0) {
                std::cout << "Server disconnected. Exiting..." << std::endl;
                isRunning = false;
                break;
            }
        }
        else if (bytesReceived == 0) {
            std::lock_guard<std::mutex> lock(consoleMutex);
            std::cout << "Server disconnected." << std::endl;
            isRunning = false;
            break;
        }
        else {
            std::lock_guard<std::mutex> lock(consoleMutex);
            std::cerr << "Error receiving data. Error: " << WSAGetLastError() << std::endl;
            isRunning = false;
            break;
        }
    }
}

int main() {
    // Initialize Winsock
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed. Error: " << WSAGetLastError() << std::endl;
        return 1;
    }

    // Create a socket
    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Failed to create socket. Error: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr = {};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serverAddr.sin_port = htons(PORT);

    if (connect(clientSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Unable to connect to server. Error: " << WSAGetLastError() << std::endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Connected to server! Start chatting..." << std::endl;

    // Keep track of the running state
    bool isRunning = true;

    // Start a thread to handle receiving messages
    std::thread receiverThread(receiveMessages, clientSocket, std::ref(isRunning));

    // Main thread handles sending messages
    std::string message;
    while (isRunning) {
        std::getline(std::cin, message);
        if (message == "exit") {
            isRunning = false;
            send(clientSocket, message.c_str(), message.length(), 0);
            break;
        }
        send(clientSocket, message.c_str(), message.length(), 0);
    }

    // Clean up
    receiverThread.join();
    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
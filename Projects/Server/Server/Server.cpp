#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <iostream>
#include <thread>
#include <string>
#include <mutex>
#pragma comment(lib, "ws2_32.lib") // Link with the Winsock library

#define PORT 8080 // Port the server will listen on

std::mutex consoleMutex; // Mutex for console synchronization

// Function to handle receiving messages from the client
void receiveMessages(SOCKET clientSocket, bool& isRunning) {
    char buffer[1024];
    while (isRunning) {
        memset(buffer, 0, sizeof(buffer)); // Clear buffer

        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesReceived > 0) {
            std::lock_guard<std::mutex> lock(consoleMutex);
            std::cout << "Client: " << buffer << std::endl;

            // If the client sends "exit", break the loop
            if (strcmp(buffer, "exit") == 0) {
                //std::lock_guard<std::mutex> lock(consoleMutex);
                std::cout << "Client requested to exit. Shutting down..." << std::endl;
                isRunning = false;
                break;
            }
        }
        else if (bytesReceived == 0) {
            // Graceful disconnect from client
            std::lock_guard<std::mutex> lock(consoleMutex);
            std::cout << "Client disconnected." << std::endl;
            isRunning = false;
            break;
        }
        else {
            // Handle receiving error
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
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket == INVALID_SOCKET) {
        std::cerr << "Failed to create socket. Error: " << WSAGetLastError() << std::endl;
        WSACleanup();
        return 1;
    }

    // Bind the socket to IP address and port
    sockaddr_in serverAddr = {};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed. Error: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Start listening on the socket
    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "Listen failed. Error: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Server is listening on port " << PORT << "..." << std::endl;

    // Accept a client connection
    sockaddr_in clientAddr;
    int clientAddrSize = sizeof(clientAddr);
    SOCKET clientSocket = accept(serverSocket, (sockaddr*)&clientAddr, &clientAddrSize);
    if (clientSocket == INVALID_SOCKET) {
        std::cerr << "Accept failed. Error: " << WSAGetLastError() << std::endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    std::cout << "Client connected! Start chatting..." << std::endl;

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
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
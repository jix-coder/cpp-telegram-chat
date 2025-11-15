// server.cpp
// Minimal multiclient chat server using WinSock2 and std::thread

#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <algorithm>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib") // safe to keep; MinGW ignores pragma but -lws2_32 needed when compiling

using namespace std;

// Global list of connected clients and a mutex to protect it
vector<SOCKET> clients;
mutex clients_mutex;

void broadcastMessage(const string &msg, SOCKET excludeSocket) {
    lock_guard<mutex> lock(clients_mutex);
    for (SOCKET client : clients) {
        if (client != excludeSocket) {
            int sent = send(client, msg.c_str(), static_cast<int>(msg.size()), 0);
            if (sent == SOCKET_ERROR) {
                // ignore send errors here; cleanup is done in client handler
            }
        }
    }
}

void handleClient(SOCKET clientSocket) {
    char buffer[1024];
    while (true) {
        ZeroMemory(buffer, sizeof(buffer));
        int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesReceived <= 0) {
            // client disconnected or error
            break;
        }
        string msg(buffer, bytesReceived);

        // Optional: print on server console
        cout << "Received: " << msg << endl;

        // Broadcast to other clients (keep the sender out)
        broadcastMessage(msg, clientSocket);
    }

    // Remove client from list and close socket
    {
        lock_guard<mutex> lock(clients_mutex);
        clients.erase(remove(clients.begin(), clients.end(), clientSocket), clients.end());
    }
    closesocket(clientSocket);
    cout << "Client disconnected.\n";
}

int main() {
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (result != 0) {
        cerr << "WSAStartup failed: " << result << endl;
        return 1;
    }

    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        cerr << "Error at socket(): " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // bind to all interfaces
    serverAddr.sin_port = htons(8080);      // port

    if (bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "bind failed: " << WSAGetLastError() << endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        cerr << "listen failed: " << WSAGetLastError() << endl;
        closesocket(listenSocket);
        WSACleanup();
        return 1;
    }

    cout << "Server listening on port 8080..." << endl;

    while (true) {
        sockaddr_in clientAddr;
        int clientSize = sizeof(clientAddr);
        SOCKET clientSocket = accept(listenSocket, (sockaddr*)&clientAddr, &clientSize);
        if (clientSocket == INVALID_SOCKET) {
            cerr << "accept failed: " << WSAGetLastError() << endl;
            continue; // keep server running
        }

        // Add new client to list
        {
            lock_guard<mutex> lock(clients_mutex);
            clients.push_back(clientSocket);
        }

        // Spawn a thread to handle this client
        thread t(handleClient, clientSocket);
        t.detach(); // we don't join; detached threads handle client lifetimes

        cout << "New client connected." << endl;
    }

    // Cleanup (unreachable in current loop, but good practice)
    closesocket(listenSocket);
    WSACleanup();
    return 0;
}
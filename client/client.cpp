// client.cpp
// Simple chat client for the server above. Two threads: send input and receive from server.

#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

atomic<bool> running(true);

void receiveThread(SOCKET sock) {
    char buffer[1024];
    while (running) {
        ZeroMemory(buffer, sizeof(buffer));
        int bytes = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes > 0) {
            string msg(buffer, bytes);
            cout << "\n[Remote] " << msg << "\n> " << flush;
        } else if (bytes == 0) {
            cout << "\nServer closed connection.\n";
            running = false;
            break;
        } else {
            // error
            cout << "\nrecv failed: " << WSAGetLastError() << endl;
            running = false;
            break;
        }
    }
}

void sendThread(SOCKET sock) {
    string line;
    while (running && getline(cin, line)) {
        if (line == "/quit") {
            running = false;
            break;
        }
        int sent = send(sock, line.c_str(), static_cast<int>(line.size()), 0);
        if (sent == SOCKET_ERROR) {
            cout << "send failed: " << WSAGetLastError() << endl;
            running = false;
            break;
        }
    }
}

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0) {
        cerr << "WSAStartup failed." << endl;
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        cerr << "socket failed: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    string serverIP = "127.0.0.1"; // localhost
    int serverPort = 8080;

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    inet_pton(AF_INET, serverIP.c_str(), &serverAddr.sin_addr);
    serverAddr.sin_port = htons(serverPort);

    if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        cerr << "connect failed: " << WSAGetLastError() << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server. Type messages and press Enter. Type /quit to exit.\n> ";

    thread r(receiveThread, sock);
    thread s(sendThread, sock);

    s.join();
    running = false; // signal receiver to stop
    // shutdown and close the socket to unblock recv on the other thread
    shutdown(sock, SD_BOTH);
    closesocket(sock);

    if (r.joinable()) r.join();

    WSACleanup();
    cout << "Client exited." << endl;
    return 0;
}
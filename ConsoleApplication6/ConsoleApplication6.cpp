#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <fstream>
#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main() {
	//Клієнтська частина
    SetConsoleOutputCP(1251);
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    ifstream file("text.rtf", ios::binary);
    if (!file) {
        cout << "Файл не знайдено\n";
        return 1;
    }
    char buffer[1024];
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        int bytes = file.gcount();

        sendto(clientSocket, buffer, bytes, 0,
            (sockaddr*)&serverAddr, sizeof(serverAddr));

        cout << "Відправлено: " << bytes << " байт\n";
    }
    cout << "Файл відправлено\n";
    file.close();
    closesocket(clientSocket);
    WSACleanup();
    return 0;
}

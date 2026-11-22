#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <cstring>
#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return 1;

    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) { WSACleanup(); return 1; }

    sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(1280);
    inet_pton(AF_INET, "127.0.0.1", &dest_addr.sin_addr);

    //Соединение устанавливается ОДИН раз, до цикла: поток на
    //сервере должен жить, пока клиент не завершит работу.
    if (connect(s, (sockaddr*)&dest_addr, sizeof(dest_addr))
        == SOCKET_ERROR) {
        cout << "connect: " << WSAGetLastError() << endl;
        closesocket(s); WSACleanup(); return 1;
    }

    char buf[1024];
    while (true) {
        cout << "Enter command (GET,Name | ADD,Country,Company,Qty,Name | DEL,Name | LIST | empty to quit):" << endl;
        cin.getline(buf, sizeof(buf));
        if (!cin.good() || buf[0] == '\0') break;

        int len = (int)strlen(buf);
        if (send(s, buf, len, 0) == SOCKET_ERROR) break;

        // Читаем 4 байта длины
        int netlen = 0;
        if (recv(s, (char*)&netlen, sizeof(netlen), 0) <= 0) break;
        int msg_len = ntohl(netlen);

        // Читаем ответ
        int n = recv(s, buf, msg_len, 0);
        if (n <= 0) break;
        buf[n] = '\0';
        cout << buf << endl;
    }

    shutdown(s, SD_SEND);
    closesocket(s);
    WSACleanup();
    return 0;
}
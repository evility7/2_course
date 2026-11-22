#define WIN32_LEAN_AND_MEAN
#define _CRT_SECURE_NO_WARNINGS

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <iostream> 
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

using namespace std;
#pragma comment(lib, "ws2_32.lib")

int main() {
    // 1. Инициализация Winsock
    WORD wVersionRequested = MAKEWORD(2, 2);
    WSADATA wsaData;
    if (WSAStartup(wVersionRequested, &wsaData) != 0) {
        cout << "WSAStartup failed" << endl;
        return 1;
    }

    // 2. Создание сокета
    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) {
        cout << "socket failed: " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    // 3. Настройка адреса и порта
    sockaddr_in local;
    local.sin_family = AF_INET;
    local.sin_port = htons(1280);
    local.sin_addr.s_addr = htonl(INADDR_ANY);

    BOOL reuse = TRUE;
    setsockopt(s, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));

    // 4. Привязка
    if (bind(s, (struct sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        cout << "bind failed: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // 5. Прослушивание
    if (listen(s, SOMAXCONN) == SOCKET_ERROR) {
        cout << "listen failed: " << WSAGetLastError() << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout << "Server ready on port 1280..." << endl << endl;

    // 6. Главный цикл обработки клиентов
    while (true) {
        char res[100], b[255];
        sockaddr_in remote_addr;
        int size = sizeof(remote_addr);

        SOCKET s2 = accept(s, (struct sockaddr*)&remote_addr, &size);
        if (s2 == INVALID_SOCKET) {
            cout << "accept error: " << WSAGetLastError() << endl;
            break;
        }

        cout << "Client connected." << endl;

        // Читаем одно сообщение от клиента
        int n = recv(s2, b, sizeof(b) - 1, 0);
        if (n > 0) {
            b[n] = '\0';

            int count = 0;
            for (int j = 0; j < n; j++) {
                if (b[j] == 'a') count++;
            }

            _itoa(count, res, 10);

            // Имитация долгой обработки (5 секунд)
            Sleep(5000);

            // Отправка ответа
            send(s2, res, (int)strlen(res), 0);
            cout << "Sent response: " << res << endl;
        }

        // Закрываем сокет клиента
        closesocket(s2);
        cout << "Client disconnected." << endl << endl;
    }

    // 7. Корректное завершение работы (ВЫНЕСЕНО ИЗ ЦИКЛА)
    closesocket(s);
    WSACleanup();
    return 0;
}
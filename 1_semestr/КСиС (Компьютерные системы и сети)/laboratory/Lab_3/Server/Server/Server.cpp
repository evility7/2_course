#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

struct Product {
    string country;
    string company;
    string name;
    int counter;
};

vector<Product> warehouse = {
    {"Germany", "Bosch", "Washing Machine", 15},
    {"Japan", "Sony", "PlayStation 5", 8},
    {"USA", "Apple", "iPhone 17", 25},
    {"South Korea", "Samsung", "TV OLED", 10},
    {"China", "Xiaomi", "Robot Vacuum", 40},
    {"Germany", "Miele", "Coffee Maker", 5}
};

DWORD WINAPI ThreadFunc(LPVOID param) {
    SOCKET s2 = *(SOCKET*)param;
    delete (SOCKET*)param;

    char buf[100], buf1[100];
    int n;

    while ((n = recv(s2, buf, sizeof(buf) - 1, 0)) > 0) {
        buf[n] = '\0';
        string user_product = buf;

        while (!user_product.empty() && (user_product.back() == '\n' || user_product.back() == '\r')) {
            user_product.pop_back();
        }

        int result_counter = 0;
        for (const Product element : warehouse) {
            if (element.name == user_product) {
                result_counter = element.counter;
                break;
            }
        }

        string result = "Quantity of the requested product is " + to_string(result_counter);
        send(s2, result.c_str(), (int)result.length(), 0);
        cout << "Sent response: " << result << endl;
    }

    closesocket(s2);
    return 0;
}

int main()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return 1;

    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) { WSACleanup(); return 1; }

    sockaddr_in local_addr;
    memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(1280);
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(s, (sockaddr*)&local_addr, sizeof(local_addr)) == SOCKET_ERROR) {
        cout << "bind failed: " << WSAGetLastError() << endl;
        closesocket(s); WSACleanup(); return 1;
    }

    if (listen(s, SOMAXCONN) == SOCKET_ERROR) {
        cout << "listen: " << WSAGetLastError() << endl;
        closesocket(s); WSACleanup(); return 1;
    }

    cout << "Server receive ready" << endl << endl;

    while (true) {
        sockaddr_in client_addr;
        int client_addr_size = sizeof(client_addr);
        SOCKET client_socket = accept(s, (sockaddr*)&client_addr, &client_addr_size);

        if (client_socket == INVALID_SOCKET) {
            cout << "accept: " << WSAGetLastError() << endl;
            break;
        }

        SOCKET* arg = new SOCKET(client_socket);
        HANDLE h = CreateThread(NULL, 0, ThreadFunc, arg, 0, NULL);

        if (h) {
            CloseHandle(h);
        }
        else {
            closesocket(client_socket);
            delete arg;
        }
    }

    closesocket(s);
    WSACleanup();
    return 0;
}
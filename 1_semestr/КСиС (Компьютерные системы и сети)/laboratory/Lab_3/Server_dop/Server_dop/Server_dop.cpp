#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <sstream>
#include <algorithm>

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

// Критическая секция
CRITICAL_SECTION cs;

DWORD WINAPI ThreadFunc(LPVOID param) {
    SOCKET s2 = *(SOCKET*)param;
    delete (SOCKET*)param;

    char buf[100];
    int n;

    while ((n = recv(s2, buf, sizeof(buf) - 1, 0)) > 0) {
        buf[n] = '\0';
        string user_product = buf;

        while (!user_product.empty() && (user_product.back() == '\n' || user_product.back() == '\r')) {
            user_product.pop_back();
        }

        stringstream ss(user_product);
        string cmd;
        getline(ss, cmd, ',');

        string result = "";

        // Захватываем критическую секцию
        EnterCriticalSection(&cs);

        if (cmd == "GET") {
            string product_name;
            getline(ss, product_name);

            int result_counter = 0;
            for (const Product element : warehouse) {
                if (element.name == product_name) {
                    result_counter = element.counter;
                    break;
                }
            }
                result = "Quantity of the requested product is " + to_string(result_counter);
        }
        else if (cmd == "ADD") {
            // Формат: ADD,Страна,Фирма,Количество,Наименование
            string country, company, count_str, product_name;
            if (getline(ss, country, ',') &&
                getline(ss, company, ',') &&
                getline(ss, count_str, ',') &&
                getline(ss, product_name))
            {
                int count = stoi(count_str);
                warehouse.push_back({ country, company, product_name, count });
                result = "Product added successfully";
            }
            else {
                result = "Error: Invalid ADD syntax";
            }
        }
        else if (cmd == "DEL") {
            string product_name;
            getline(ss, product_name);

            // переносим удаляемые элементы в конец массива
            auto it = remove_if(warehouse.begin(), warehouse.end(), [&](const Product& p) {
                return p.name == product_name;
                });

            if (it != warehouse.end()) {
                warehouse.erase(it, warehouse.end()); // удаляем помещенные в конец элементы
                result = "Product deleted successfully";
            }
            else {
                result = "Product not found";
            }
        }
        else if (cmd == "LIST") {
            for (size_t i = 0; i < warehouse.size(); i++) {
                result += to_string(i + 1) + ". " + warehouse[i].name + " [" + warehouse[i].company + ", " + warehouse[i].country + "] - " + to_string(warehouse[i].counter) + " pcs\n";
            }
        }
        else {
            // Если клиент передал просто название товара
            int result_counter = 0;
            for (const Product element : warehouse) {
                if (element.name == user_product) {
                    result_counter = element.counter;
                    break;
                }
            }
                result = "Quantity of the requested product is " + to_string(result_counter);
        }

        // Освобождаем критическую секцию перед отправкой ответа
        LeaveCriticalSection(&cs);

        // Отправка длины ответа
        int len = (int)result.length();
        int netlen = htonl(len);
        send(s2, (char*)&netlen, sizeof(netlen), 0);

        // Отправка самого текста ответа
        send(s2, result.c_str(), len, 0);
        cout << "Sent response: " << result << endl;
    }

    closesocket(s2);
    return 0;
}

int main()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return 1;

    // Инициализация критической секции
    InitializeCriticalSection(&cs);

    SOCKET s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s == INVALID_SOCKET) { DeleteCriticalSection(&cs); WSACleanup(); return 1; }

    sockaddr_in local_addr;
    memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(1280);
    local_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(s, (sockaddr*)&local_addr, sizeof(local_addr)) == SOCKET_ERROR) {
        cout << "bind failed: " << WSAGetLastError() << endl;
        closesocket(s); DeleteCriticalSection(&cs); WSACleanup(); return 1;
    }

    if (listen(s, SOMAXCONN) == SOCKET_ERROR) {
        cout << "listen: " << WSAGetLastError() << endl;
        closesocket(s); DeleteCriticalSection(&cs); WSACleanup(); return 1;
    }

    cout << "Server receive ready" << endl << endl;

    while (true)
    {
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
    DeleteCriticalSection(&cs);
    WSACleanup();
    return 0;
}
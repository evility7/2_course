#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <iostream>
#include <cstring>
#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main(void) {
	WORD wVersionRequested; WSADATA wsaData;
	int err; wVersionRequested = MAKEWORD(2, 2);
	err = WSAStartup(wVersionRequested, &wsaData);

	SOCKET s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
	if (s == INVALID_SOCKET) {
		cout << "socket: " << WSAGetLastError() << endl;
		WSACleanup(); return 1;
	}

	struct sockaddr_in ad; ad.sin_port = htons(1024); ad.sin_family = AF_INET;
	ad.sin_addr.s_addr = htonl(INADDR_ANY);

	BOOL reuse = TRUE;
	setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
		(const char*)&reuse, sizeof(reuse));

	if (bind(s, (struct sockaddr*)&ad, sizeof(ad))
		== SOCKET_ERROR) {
		cout << "bind: " << WSAGetLastError() << endl;
		closesocket(s); WSACleanup(); return 1;
	}

	char b[20000], tmp = '\0';
	sockaddr_in from;   //адрес клиента, отдельно от ad
	int fromlen = sizeof(from);

	while (true) {   //сервер обслуживает запросы в цикле
		int rv = recvfrom(s, b, sizeof(b) - 1, 0,
			(struct sockaddr*)&from, &fromlen);

		if (rv == SOCKET_ERROR) {
			cout << "recvfrom failed: "
				<< WSAGetLastError() << endl;
			continue;
		}
		b[rv] = '\0';
		cout << b << endl;

		string result = "";
		int count = 0;

		if (rv > 15) {
			for (int i = 0; i < rv; i++) {
				char ch = b[i];
				if (ch >= 'a' && ch <= 'z') {
					count++;
				}
				else {
					result += ch;
				}
			}
		}
		else {
			result = b;
		}

		string join_str = "Result string: " + result + ". Delete symbols: " + to_string(count);

		sendto(s, join_str.c_str(), join_str.length(), 0, (struct sockaddr*)&from, fromlen);
	}   //конец цикла обслуживания

	closesocket(s);
	WSACleanup();
	return 0;
}

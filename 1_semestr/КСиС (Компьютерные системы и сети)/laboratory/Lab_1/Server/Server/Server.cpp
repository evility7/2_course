#pragma comment(lib, "ws2_32.lib")
#define _CRT_SECURE_NO_WARNINGS

#include <sstream>
#include <iostream> 
#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>

using namespace std;

int main() {
	WORD wVersionRequested;
	WSADATA wsaData; 
	wVersionRequested = MAKEWORD(2, 2);
	WSAStartup(wVersionRequested, &wsaData);

	SOCKET s = socket(AF_INET, SOCK_STREAM, 0); 

	struct sockaddr_in local; local.sin_family = AF_INET; local.sin_port = htons(1280); local.sin_addr.s_addr = htonl(INADDR_ANY);
	BOOL reuse = TRUE;
	setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
		(const char*)&reuse, sizeof(reuse)); 

	if (bind(s, (struct sockaddr*)&local, sizeof(local))
		== SOCKET_ERROR) {
		cout << "bind: " << WSAGetLastError() << endl;
		closesocket(s); WSACleanup(); return 1;
	}

	int r = listen(s, SOMAXCONN);

	while (true) {
		char res[100], b[255]; int n;

		sockaddr_in remote_addr;
		int size = sizeof(remote_addr);
		SOCKET s2 = accept(s, (struct sockaddr*)&remote_addr, &size);

		if (s2 == INVALID_SOCKET) {
			continue;
		}

		while ((n = recv(s2, b, sizeof(b) - 1, 0)) > 0) { 
			b[n] = '\0'; int i = 0;
			double x1, y1, x2, y2, px, py;

			stringstream str(b);
			if (!(str >> x1 >> y1 >> x2 >> y2 >> px >> py)) {
				snprintf(res, sizeof(res), "Invalid coordinates format.\n");
				send(s2, res, (int)strlen(res), 0);
				continue;
			}

			double min_x = ((x1) < (x2)) ? (x1) : (x2);
			double max_x = ((x1) > (x2)) ? (x1) : (x2);
			double min_y = ((y1) < (y2)) ? (y1) : (y2);
			double max_y = ((y1) > (y2)) ? (y1) : (y2);

			if (px >= min_x && px <= max_x && py >= min_y && py <= max_y) {
				snprintf(res, sizeof(res), "Point is in the area.\n");
			}
			else {
				snprintf(res, sizeof(res), "Point is not in the area.\n");
			}

			send(s2, res, (int)strlen(res), 0);
		}
		closesocket(s2);
	}

	closesocket(s);
	WSACleanup();
}
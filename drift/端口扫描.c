#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdlib.h>
#include <string.h>
#include <iphlpapi.h>
#include <icmpapi.h>
#include <windows.h>

#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "ws2_32.lib")



void scan(const char* ip, int port) {
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) return;


    unsigned long timeout = 300;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    struct sockaddr_in addr = { 0 };
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) == 0) {
        printf("端口 %d 开放", port);
    }
    else {
        printf("端口 %d 关闭/过滤", port);
    }

    closesocket(sock);
}


int main() {
    //开始运行端口扫描
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        return 1;
    }

    char ip[16];
    int port_start, port_end;

    printf("IP: ");
    scanf_s("%15s", ip, (unsigned)sizeof(ip));
    printf("起始端口: ");
    scanf_s("%d", &port_start);
    printf("结束端口:");
    scanf_s("%d", &port_end);

    clock_t start, end;
    for (int port = port_start; port <= port_end; port++) {
        start = clock();
        scan(ip, port);
        end = clock();
        printf("   端口%d响应时间为%.3fs \n",port,(double)(end - start) / CLOCKS_PER_SEC);
    }

    WSACleanup();
    return 0;
}
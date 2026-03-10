/*#define _CRT_SECURE_NO_WARNINGS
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




//验证输入的网络地址格式是否正确
int Network(const char* ipStr) {
    if (!ipStr) return 0;
    struct in_addr addr;
    if (inet_pton(AF_INET, ipStr, &addr) != 1) return 0;
}


    int main() {


        // ping主机
        char input[32];
        char baseIP[32];
        printf("输入网段初始 (e.g., 192.168.1.1): ");
        if (scanf_s("%31s", input, (unsigned)_countof(input)) != 1) {
            printf("错误输入\n");
            return 1;
        }

        if (!Network(input)) {
            printf("不合法的IP输入\n");
            return 1;
        }

        strncpy_s(baseIP, sizeof(baseIP), input, _TRUNCATE);
        char* lastDot = strrchr(baseIP, '.');
        if (!lastDot) {
            printf("不可ping.\n");
            return 1;
        }
        *lastDot = '\0';

        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);

        int n;
        printf("输入扫描主机数量 (1-254): ");
        scanf_s("%d", &n);
        printf("扫描 %s.1 - %s.%d...\n", baseIP, baseIP, n);

        HANDLE hIcmpFile;
        char sendBuf[32] = { 0 };
        unsigned long sendBufLen = sizeof(sendBuf);
        unsigned long replySize = sizeof(ICMP_ECHO_REPLY) + sendBufLen + 8;
        char* recvBuf = malloc(1024);
        if (recvBuf == NULL) {
            printf("内存分配失败\n");
            WSACleanup();
            return 1;
        }
        unsigned long timeout = 500;

        for (int i = 1; i <= n; i++) {
            clock_t start, end;
            start = clock();
            char target[32];
            sprintf_s(target, sizeof(target), "%s.%d", baseIP, i);
            unsigned long ipAddr = inet_addr(target);
            if (ipAddr == INADDR_NONE) {
                printf("主机 %s: IP 地址无效\n", target);
                continue;
            }

            hIcmpFile = IcmpCreateFile();
            if (hIcmpFile == INVALID_HANDLE_VALUE) {
                printf("扫描失败，退出.\n");
                break;
            }

            unsigned long ret = IcmpSendEcho(hIcmpFile, ipAddr, sendBuf, sendBufLen, NULL, recvBuf, replySize, timeout);
            if (ret != 0) {
                PICMP_ECHO_REPLY pEchoReply = (PICMP_ECHO_REPLY)recvBuf;
                end = clock();
                if (pEchoReply->Status == IP_SUCCESS) {

                    printf("主机 %s 存活\n", target);
                    printf("响应时间为%.3fs\n", (double)(end - start) / CLOCKS_PER_SEC);
                }
                else {
                    printf("主机%s无响应\n", target);
                    printf("响应时间%.3fs\n", (double)(end - start) / CLOCKS_PER_SEC);
                }
            }
            else if (ret = 0) {
                printf("主机%s 超时未响应\n", target);

            }

            IcmpCloseHandle(hIcmpFile);
            Sleep(10);
        }
        free(recvBuf);
        WSACleanup();
        printf("扫描结束\n");
        return 0;
    }*/
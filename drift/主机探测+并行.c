/*#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <iphlpapi.h>
#include <icmpapi.h>
#include <time.h>

#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "ws2_32.lib")

// 检查 IP 合法性
int IsValidIP(const char* ipStr) {
    if (!ipStr) return 0;
    struct in_addr addr;
    return (inet_pton(AF_INET, ipStr, &addr) == 1);
}

// 单个主机 ping 测试（返回 1 存活，0 不存活或超时）
int PingHost(const char* baseIP, int hostId, double* outTimeSec) {
    char fullIP[32];
    sprintf_s(fullIP, sizeof(fullIP), "%s.%d", baseIP, hostId);

    if (inet_addr(fullIP) == INADDR_NONE) {
        return 0;
    }

    HANDLE hIcmp = IcmpCreateFile();
    if (hIcmp == INVALID_HANDLE_VALUE) {
        return 0;
    }

    char sendBuf[32] = { 0 };
    char recvBuf[1024];
    DWORD replySize = sizeof(ICMP_ECHO_REPLY) + sizeof(sendBuf) + 8;
    DWORD timeout = 500;

    clock_t start = clock();
    DWORD ret = IcmpSendEcho(hIcmp, inet_addr(fullIP), sendBuf, sizeof(sendBuf), NULL, recvBuf, replySize, timeout);
    clock_t end = clock();

    IcmpCloseHandle(hIcmp);

    *outTimeSec = (double)(end - start) / CLOCKS_PER_SEC;

    if (ret != 0) {
        PICMP_ECHO_REPLY pEcho = (PICMP_ECHO_REPLY)recvBuf;
        return (pEcho->Status == IP_SUCCESS);
    }
    return 0;
}

// 线程参数
typedef struct {
    char baseIP[24];   // 如 "192.168.1"
    int startHost;
    int endHost;
    int threadId;
} ThreadArgs;

DWORD WINAPI ThreadFunction(LPVOID arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    printf("[Thread %d] Scanning hosts %d to %d\n", args->threadId, args->startHost, args->endHost);

    for (int i = args->startHost; i <= args->endHost; i++) {
        double timeSec;
        int alive = PingHost(args->baseIP, i, &timeSec);

        // 简单同步输出（实际可用临界区）
        if (alive) {
            printf("主机 %s.%d 存活 (响应时间: %.3f s)\n", args->baseIP, i, timeSec);
        }
        else {
            printf("主机 %s.%d 无响应 (耗时: %.3f s)\n", args->baseIP, i, timeSec);
        }
    }

    free(args);
    return 0;
}

int main() {

    FILE* file = fopen("data.txt", "w");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }
    // 初始化 Winsock（用于 inet_addr）
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "WSAStartup failed\n");
        return 1;
    }

    char inputIP[32];
    printf("输入网段 (如 192.168.1.50): ");
    scanf_s("%31s", inputIP, (unsigned)_countof(inputIP));

    if (!IsValidIP(inputIP)) {
        printf("无效 IP 地址\n");
        WSACleanup();
        return 1;
    }

    char baseIP[24];
    strncpy_s(baseIP, sizeof(baseIP), inputIP, _TRUNCATE);
    char* lastDot = strrchr(baseIP, '.');
    if (!lastDot) {
        printf("IP 格式错误\n");
        WSACleanup();
        return 1;
    }
    *lastDot = '\0';


    int startHost, endHost;
    printf("起始主机号 (1-254): ");
    scanf_s("%d", &startHost);
    printf("结束主机号 (1-254): ");


    scanf_s("%d", &endHost);

    if (startHost < 1 || endHost > 254 || startHost > endHost) {
        printf("主机号范围无效\n");
        WSACleanup();
        return 1;
    }

    const int num_threads = 4;
    HANDLE threads[4];

    int total = endHost - startHost + 1;
    int perThread = total / num_threads;
    int remainder = total % num_threads;

    int current = startHost;

    for (int i = 0; i < num_threads && current <= endHost; i++) {
        int localStart = current;
        int localEnd = localStart + perThread - 1;
        if (i < remainder) localEnd++;
        if (localEnd > endHost) localEnd = endHost;

        ThreadArgs* args = (ThreadArgs*)malloc(sizeof(ThreadArgs));
        strcpy_s(args->baseIP, sizeof(args->baseIP), baseIP);
        args->startHost = localStart;
        args->endHost = localEnd;
        args->threadId = i;

        threads[i] = CreateThread(NULL, 0, ThreadFunction, args, 0, NULL);
        if (!threads[i]) {
            perror("CreateThread");
            exit(1);
        }

        current = localEnd + 1;
    }

    WaitForMultipleObjects(num_threads, threads, TRUE, INFINITE);

    for (int i = 0; i < num_threads; i++) {
        CloseHandle(threads[i]);
    }

    WSACleanup();
    printf("扫描完成。\n");
    return 0;
}*/
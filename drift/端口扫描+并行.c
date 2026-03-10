/*#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#pragma comment(lib, "ws2_32.lib")

// 扫描单个端口（无打印，仅返回是否开放）
int scan_port(const char* ip, int port) {
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) return 0;

    unsigned long timeout = 500; 
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    struct sockaddr_in addr = { 0 };
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &addr.sin_addr);

    int result = (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) == 0);
    closesocket(sock);
    return result;
}

// 线程参数结构体
typedef struct {
    char ip[16];
    int port_start;
    int port_end;
    int thread_id;
} ThreadArgs;

DWORD WINAPI ThreadFunction(LPVOID arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    printf("[Thread %d] Scanning ports %d to %d\n", args->thread_id, args->port_start, args->port_end);

    for (int port = args->port_start; port <= args->port_end; port++) {
        clock_t start = clock();
        int is_open = scan_port(args->ip, port);
        clock_t end = clock();
        double time_sec = (double)(end - start) / CLOCKS_PER_SEC;

        // 使用临界区或直接 printf（简单场景可接受）
        if (is_open) {
            printf("端口 %d 开放 (响应时间: %.3f s)\n", port, time_sec);
        }
        else {
            printf("端口 %d 关闭/过滤 (响应时间: %.3f s)\n", port, time_sec);
        }
    }

    free(args); // 释放传入的参数内存
    return 0;
}

int main() {
    // 初始化 Winsock（仅一次！）
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "WSAStartup failed\n");
        return 1;
    }

    // 主线程获取输入
    char ip[16];
    int port_start, port_end;
    printf("IP: ");
    scanf_s("%15s", ip, (unsigned)_countof(ip));
    printf("起始端口: ");
    scanf_s("%d", &port_start);
    printf("结束端口: ");
    scanf_s("%d", &port_end);

    const int num_threads = 4;
    HANDLE threads[4];

    int total_ports = port_end - port_start + 1;
    int ports_per_thread = total_ports / num_threads;
    int remainder = total_ports % num_threads;

    int current_port = port_start;

    for (int i = 0; i < num_threads; i++) {
        // 分配端口区间
        int local_start = current_port;
        int local_end = local_start + ports_per_thread - 1;
        if (i < remainder) {
            local_end++; // 前 remainder 个线程多分一个端口
        }
        if (local_end > port_end) local_end = port_end;

        // 准备线程参数
        ThreadArgs* args = (ThreadArgs*)malloc(sizeof(ThreadArgs));
        strcpy_s(args->ip, sizeof(args->ip), ip);
        args->port_start = local_start;
        args->port_end = local_end;
        args->thread_id = i;

        threads[i] = CreateThread(NULL, 0, ThreadFunction, args, 0, NULL);
        if (threads[i] == NULL) {
            perror("CreateThread");
            exit(1);
        }

        current_port = local_end + 1;
        if (current_port > port_end) break; // 防止创建空任务线程
    }

    // 等待所有线程完成
    WaitForMultipleObjects(num_threads, threads, TRUE, INFINITE);

    // 清理
    for (int i = 0; i < num_threads; i++) {
        CloseHandle(threads[i]);
    }

    WSACleanup(); // 仅一次！
    printf("扫描完成。\n");
    return 0;
}*/
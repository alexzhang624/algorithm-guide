#include <stdio.h>
#include <stdlib.h>

#include <winsock2.h>
//#pragma comment(lib, "ws2_32.a")

#define BUF_SIZE 1024

int main()
{
    WSADATA wsaData;
    SOCKET  socketC;
    SOCKADDR_IN serverAddr;
    char sendbuf[BUF_SIZE] = "Hello UDP World!";
    int nRet;

    nRet = WSAStartup(MAKEWORD(1,1), &wsaData);
    if (nRet != 0) {
        fprintf(stderr, "WSAStartup failed: %d\n", nRet);
        return 1;
    }

    socketC = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (socketC == INVALID_SOCKET) {
        fprintf(stderr, "socket() failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5679);
    serverAddr.sin_addr.s_addr = inet_addr("192.168.2.3");

    nRet = sendto(socketC, sendbuf, sizeof(sendbuf), 0, (SOCKADDR*)&serverAddr, sizeof(serverAddr));
    if (nRet == SOCKET_ERROR) {
        fprintf(stderr, "sendto() failed: %d\n", WSAGetLastError());
        closesocket(socketC);
        WSACleanup();
        return 1;
    }

    closesocket(socketC);
    WSACleanup();

    printf("Hello world!\n");
    return 0;
}

/*
//文件:tcp_c.c
//描述:tcp客户端源程序
#include <stdio.h>
#include <winsock2.h>
#pragma comment(lib, "WS2_32.lib")

#define BUF_SIZE 1024
int main(int argc, char* argv)
{
    WSADATA wsaData;
    SOCKADDR_IN serverAddr;
    SOCKET socketC;
    char sendbuf[BUF_SIZE] = "Hello TCP World!";
    int nRet;

    nRet = WSAStartup(MAKEWORD(1,1), &wsaData);
    if (nRet != 0) {
        fprintf(stderr, "WSAStartup failed: %d\n", nRet);
        return 1;
    }

    socketC = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (socketC == INVALID_SOCKET) {
        fprintf(stderr, "socket() failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5678);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(socketC, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        fprintf(stderr, "connect() failed: %d\n", WSAGetLastError());
        closesocket(socketC);
        WSACleanup();
        return 1;
    }

    nRet = send(socketC, sendbuf, sizeof(sendbuf), 0);
    if (nRet == SOCKET_ERROR) {
        fprintf(stderr, "send() failed: %d\n", WSAGetLastError());
    }

    closesocket(socketC);
    WSACleanup();
    return 0;
}
//文件:tcp_s.c
//描述:tcp服务器端源程序
#include <stdio.h>
#include <winsock2.h>
#pragma comment(lib, "WS2_32.lib")

#define BUF_SIZE 1024
int main(int argc, char** argv)
{
    WSADATA wsaData;
    SOCKET  socketL;  // socket for listening
    SOCKET  socketC;  // socket for Communication
    SOCKADDR_IN serverAddr;
    int nRet = -1;
    char recvbuf[BUF_SIZE];

    nRet = WSAStartup(MAKEWORD(1,1), &wsaData);
    if (nRet != 0) {
        fprintf(stderr, "WSAStartup failed: %d\n", nRet);
        return 1;
    }

    socketL = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (socketL == INVALID_SOCKET) {
        fprintf(stderr, "socket() failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family      = AF_INET;
    serverAddr.sin_port        = htons(5678);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(socketL, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        fprintf(stderr, "bind() failed: %d\n", WSAGetLastError());
        closesocket(socketL);
        WSACleanup();
        return 1;
    }

    if (listen(socketL, 5) == SOCKET_ERROR) {
        fprintf(stderr, "listen() failed: %d\n", WSAGetLastError());
        closesocket(socketL);
        WSACleanup();
        return 1;
    }

    socketC = accept(socketL, NULL, NULL);
    if (socketC == INVALID_SOCKET)
    {
        fprintf(stderr, "accept() failed: %d\n", WSAGetLastError());
        closesocket(socketL);
        WSACleanup();
        return 1;
    }

    nRet = recv(socketC, recvbuf, sizeof(recvbuf), 0);
    if (nRet > 0)
        printf("%s ", recvbuf);
    else if (nRet == 0)
        fprintf(stderr, "Connection closed by peer\n");
    else
        fprintf(stderr, "recv() failed: %d\n", WSAGetLastError());

    closesocket(socketC);
    closesocket(socketL);

    WSACleanup();
    return 0;
}
//文件:udp_c.c
//描述:udp客户端源程序
#include <stdio.h>
#include <winsock2.h>
#pragma comment(lib, "WS2_32.lib")

#define BUF_SIZE 1024
int main(int argc, char** argv)
{
    WSADATA wsaData;
    SOCKET  socketC;
    SOCKADDR_IN serverAddr;
    char sendbuf[BUF_SIZE] = "Hello UDP World!";
    int nRet;

    nRet = WSAStartup(MAKEWORD(1,1), &wsaData);
    if (nRet != 0) {
        fprintf(stderr, "WSAStartup failed: %d\n", nRet);
        return 1;
    }

    socketC = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (socketC == INVALID_SOCKET) {
        fprintf(stderr, "socket() failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5679);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    nRet = sendto(socketC, sendbuf, sizeof(sendbuf), 0, (SOCKADDR*)&serverAddr, sizeof(serverAddr));
    if (nRet == SOCKET_ERROR) {
        fprintf(stderr, "sendto() failed: %d\n", WSAGetLastError());
    }

    closesocket(socketC);
    WSACleanup();
    return 0;
}
//文件:udp_s.c
//描述:udp服务器端源程序
#include <stdio.h>
#include <winsock2.h>
#pragma comment(lib, "WS2_32.lib")

#define BUF_SIZE 1024
int main(int argc, char** argv)
{
    WSADATA wsaData;
    SOCKET  socketC;
    SOCKADDR_IN serverAddr;
    char recvbuf[BUF_SIZE];
    int nRet;

    nRet = WSAStartup(MAKEWORD(1,1), &wsaData);
    if (nRet != 0) {
        fprintf(stderr, "WSAStartup failed: %d\n", nRet);
        return 1;
    }

    socketC = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (socketC == INVALID_SOCKET) {
        fprintf(stderr, "socket() failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5679);
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(socketC, (SOCKADDR*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        fprintf(stderr, "bind() failed: %d\n", WSAGetLastError());
        closesocket(socketC);
        WSACleanup();
        return 1;
    }

    nRet = recvfrom(socketC, recvbuf, sizeof(recvbuf), 0, 0, 0);
    if (nRet > 0)
        printf("%s ", recvbuf);
    else if (nRet == 0)
        fprintf(stderr, "No data received\n");
    else
        fprintf(stderr, "recvfrom() failed: %d\n", WSAGetLastError());

    closesocket(socketC);

    WSACleanup();
    return 0;
}
*/

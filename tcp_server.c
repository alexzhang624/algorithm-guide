/*
 * tcp_server.c - TCP server that listens for and prints one message.
 *
 * Refactored from the commented-out tcp_s section of main.c
 * to use shared net_common.h utilities.
 */

#include "net_common.h"

int main(void)
{
    WSADATA wsaData;
    SOCKET socketL;
    SOCKET socketC;
    SOCKADDR_IN serverAddr;
    int nRet = -1;
    char recvbuf[BUF_SIZE];

    if (net_init(&wsaData) != 0)
        return 1;

    socketL = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    net_set_addr(&serverAddr, NULL, 5678);

    bind(socketL, (SOCKADDR *)&serverAddr, sizeof(serverAddr));

    listen(socketL, 5);

    socketC = accept(socketL, NULL, NULL);
    if (socketC != INVALID_SOCKET) {
        nRet = recv(socketC, recvbuf, sizeof(recvbuf), 0);
        if (nRet > 0)
            printf("%s ", recvbuf);
    }

    closesocket(socketC);
    closesocket(socketL);
    net_cleanup();
    return 0;
}

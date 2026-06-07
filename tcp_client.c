/*
 * tcp_client.c - TCP client that connects and sends a message.
 *
 * Refactored from the commented-out tcp_c section of main.c
 * to use shared net_common.h utilities.
 */

#include "net_common.h"

int main(void)
{
    WSADATA wsaData;
    SOCKET socketC;
    SOCKADDR_IN serverAddr;
    char sendbuf[BUF_SIZE] = "Hello TCP World!";

    if (net_init(&wsaData) != 0)
        return 1;

    socketC = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    net_set_addr(&serverAddr, "127.0.0.1", 5678);

    connect(socketC, (SOCKADDR *)&serverAddr, sizeof(serverAddr));

    send(socketC, sendbuf, sizeof(sendbuf), 0);

    closesocket(socketC);
    net_cleanup();
    return 0;
}

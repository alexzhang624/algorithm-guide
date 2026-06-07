/*
 * udp_server.c - UDP server that receives and prints one message.
 *
 * Refactored from the commented-out udp_s section of main.c
 * to use shared net_common.h utilities.
 */

#include "net_common.h"

int main(void)
{
    WSADATA wsaData;
    SOCKET socketC;
    SOCKADDR_IN serverAddr;
    char recvbuf[BUF_SIZE];
    int nRet;

    if (net_init(&wsaData) != 0)
        return 1;

    socketC = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    net_set_addr(&serverAddr, NULL, 5679);

    bind(socketC, (SOCKADDR *)&serverAddr, sizeof(serverAddr));

    nRet = recvfrom(socketC, recvbuf, sizeof(recvbuf), 0, 0, 0);
    if (nRet > 0)
        printf("%s ", recvbuf);

    closesocket(socketC);
    net_cleanup();
    return 0;
}

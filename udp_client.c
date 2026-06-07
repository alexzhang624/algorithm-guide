/*
 * udp_client.c - UDP client that sends a message to a remote server.
 *
 * Refactored from main.c to use shared net_common.h utilities.
 */

#include "net_common.h"

int main(void)
{
    WSADATA wsaData;
    SOCKET socketC;
    SOCKADDR_IN serverAddr;
    char sendbuf[BUF_SIZE] = "Hello UDP World!";

    if (net_init(&wsaData) != 0)
        return 1;

    socketC = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    net_set_addr(&serverAddr, "192.168.2.3", 5679);

    sendto(socketC, sendbuf, sizeof(sendbuf), 0,
           (SOCKADDR *)&serverAddr, sizeof(serverAddr));

    closesocket(socketC);
    net_cleanup();

    printf("Hello world!\n");
    return 0;
}

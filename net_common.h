/*
 * net_common.h - Shared networking utilities
 *
 * Provides common includes, constants, and helper functions
 * used across all TCP/UDP client and server programs.
 */

#ifndef NET_COMMON_H
#define NET_COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>

#define BUF_SIZE 1024

/*
 * Initialize Winsock. Returns 0 on success, -1 on failure.
 */
static inline int net_init(WSADATA *wsa)
{
    if (WSAStartup(MAKEWORD(1, 1), wsa) != 0) {
        fprintf(stderr, "WSAStartup failed\n");
        return -1;
    }
    return 0;
}

/*
 * Clean up Winsock resources.
 */
static inline void net_cleanup(void)
{
    WSACleanup();
}

/*
 * Configure a SOCKADDR_IN for a given address string and port.
 * Pass NULL for addr to bind to INADDR_ANY (server mode).
 */
static inline void net_set_addr(SOCKADDR_IN *sa, const char *addr, int port)
{
    sa->sin_family = AF_INET;
    sa->sin_port   = htons(port);
    if (addr)
        sa->sin_addr.s_addr = inet_addr(addr);
    else
        sa->sin_addr.s_addr = htonl(INADDR_ANY);
}

#endif /* NET_COMMON_H */

/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       network.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of the networking abstraction for the
 *      peer-to-peer chat application. Wraps POSIX socket API
 *      calls into simpler helper functions.
 *
 *  Usage:
 *      See network.h for the public interface.
 *
 *  Notes:
 *      - Error handling strategy: the functions generally
 *        return -1 on failure and leave fatal decisions to
 *        the caller, except where explicitly documented.
 *
 * ===========================================================
 */

#include "network.h"

#include "utils.h"

#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

int net_listen(uint16_t port)
{
    int sockfd = -1;
    int optval = 1;
    struct sockaddr_in addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt");
        close(sockfd);
        return -1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(sockfd);
        return -1;
    }

    if (listen(sockfd, 1) < 0) {
        perror("listen");
        close(sockfd);
        return -1;
    }

    return sockfd;
}

int net_accept(int listen_fd)
{
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(addr);

    int conn_fd = accept(listen_fd, (struct sockaddr *)&addr, &addrlen);
    if (conn_fd < 0) {
        perror("accept");
        return -1;
    }

    return conn_fd;
}

int net_connect(const char *host, uint16_t port)
{
    if (host == NULL) {
        return -1;
    }

    int sockfd = -1;
    struct addrinfo hints;
    struct addrinfo *res = NULL;
    struct addrinfo *rp = NULL;
    char port_str[16];
    int ret;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    snprintf(port_str, sizeof(port_str), "%u", (unsigned)port);
    ret = getaddrinfo(host, port_str, &hints, &res);
    if (ret != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(ret));
        return -1;
    }

    for (rp = res; rp != NULL; rp = rp->ai_next) {
        sockfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sockfd < 0) {
            continue;
        }

        if (connect(sockfd, rp->ai_addr, rp->ai_addrlen) == 0) {
            break; /* success */
        }

        close(sockfd);
        sockfd = -1;
    }

    freeaddrinfo(res);

    if (sockfd < 0) {
        fprintf(stderr, "[peerchat][error] Failed to connect to %s:%u\n", host, (unsigned)port);
        return -1;
    }

    return sockfd;
}

ssize_t net_send_all(int sockfd, const void *buf, size_t len)
{
    const char *p = (const char *)buf;
    size_t total = 0;

    while (total < len) {
        ssize_t n = send(sockfd, p + total, len - total, 0);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (n == 0) {
            break; /* connection closed */
        }
        total += (size_t)n;
    }

    return (ssize_t)total;
}

int net_recv_line(int sockfd, char *buf, size_t maxlen)
{
    if (buf == NULL || maxlen == 0) {
        return -1;
    }

    size_t pos = 0;

    while (pos + 1 < maxlen) {
        char c;
        ssize_t n = recv(sockfd, &c, 1, 0);
        if (n < 0) {
            if (errno == EINTR) {
                continue;
            }
            return -1;
        }
        if (n == 0) {
            /* remote closed connection */
            if (pos == 0) {
                return 0;
            }
            break;
        }

        buf[pos++] = c;
        if (c == '\n') {
            break;
        }
    }

    buf[pos] = '\0';
    return (int)pos;
}

void net_close(int sockfd)
{
    if (sockfd >= 0) {
        close(sockfd);
    }
}

/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       network.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Thin abstraction layer over POSIX sockets for the
 *      peer-to-peer chat application. Provides functions for
 *      listening, accepting connections, connecting to a
 *      remote peer, and sending/receiving data.
 *
 *  Usage:
 *      Include this header and link against network.c. The
 *      rest of the application should only use these
 *      functions instead of raw socket APIs where possible.
 *
 *  Notes:
 *      - This module assumes a POSIX-like environment.
 *
 * ===========================================================
 */

#ifndef NETWORK_H
#define NETWORK_H

#include <stddef.h>
#include <stdint.h>

int  net_listen(uint16_t port);
int  net_accept(int listen_fd);
int  net_connect(const char *host, uint16_t port);

ssize_t net_send_all(int sockfd, const void *buf, size_t len);
int     net_recv_line(int sockfd, char *buf, size_t maxlen);

void net_close(int sockfd);

#endif /* NETWORK_H */

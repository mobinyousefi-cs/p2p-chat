/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       p2p_chat.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of the core peer-to-peer chat logic.
 *      Handles nickname handshake and the main I/O loop using
 *      select() to multiplex between stdin and the network
 *      socket.
 *
 *  Usage:
 *      See p2p_chat.h for the public interface.
 *
 * ===========================================================
 */

#include "p2p_chat.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/select.h>
#include <sys/types.h>
#include <unistd.h>

#include "network.h"
#include "ui.h"
#include "utils.h"

static int perform_handshake(int sockfd, ChatConfig *cfg, char *remote_nick, size_t remote_nick_size)
{
    char line[MAX_NICKNAME_LEN + 4];
    int len;

    /* Send our nickname to the remote peer */
    len = snprintf(line, sizeof(line), "%s\n", cfg->nickname);
    if (len <= 0 || (size_t)len >= sizeof(line)) {
        ui_print_error("Local nickname is too long");
        return -1;
    }

    if (net_send_all(sockfd, line, (size_t)len) != len) {
        ui_print_error("Failed to send nickname to remote peer");
        return -1;
    }

    /* Receive remote nickname */
    int n = net_recv_line(sockfd, remote_nick, remote_nick_size);
    if (n <= 0) {
        ui_print_error("Failed to receive remote nickname");
        return -1;
    }

    trim_newline(remote_nick);
    return 0;
}

int p2p_chat_run(int sockfd, ChatConfig *cfg)
{
    if (cfg == NULL) {
        return -1;
    }

    char remote_nick[MAX_NICKNAME_LEN];

    if (perform_handshake(sockfd, cfg, remote_nick, sizeof(remote_nick)) != 0) {
        return -1;
    }

    ui_print_status("You are known as: %s", cfg->nickname);
    ui_print_status("Remote peer is: %s", remote_nick);

    char inbuf[MAX_MESSAGE_LEN];
    char netbuf[MAX_MESSAGE_LEN];

    for (;;) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        FD_SET(sockfd, &readfds);

        int maxfd = sockfd > STDIN_FILENO ? sockfd : STDIN_FILENO;

        int ready = select(maxfd + 1, &readfds, NULL, NULL, NULL);
        if (ready < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("select");
            break;
        }

        /* Data from stdin (local user) */
        if (FD_ISSET(STDIN_FILENO, &readfds)) {
            if (fgets(inbuf, sizeof(inbuf), stdin) == NULL) {
                ui_print_status("Local user requested termination (EOF). Exiting chat.");
                break;
            }

            size_t len = strlen(inbuf);
            if (len == 0) {
                continue;
            }

            if (inbuf[len - 1] != '\n') {
                /* Ensure messages are newline-terminated for the protocol */
                if (len + 1 < sizeof(inbuf)) {
                    inbuf[len] = '\n';
                    inbuf[len + 1] = '\0';
                    ++len;
                }
            }

            if (net_send_all(sockfd, inbuf, len) != (ssize_t)len) {
                ui_print_error("Failed to send message to remote peer");
                break;
            }
        }

        /* Data from network (remote peer) */
        if (FD_ISSET(sockfd, &readfds)) {
            int n = net_recv_line(sockfd, netbuf, sizeof(netbuf));
            if (n < 0) {
                ui_print_error("Error while receiving data from remote peer");
                break;
            }
            if (n == 0) {
                ui_print_status("Remote peer disconnected. Exiting chat.");
                break;
            }

            trim_newline(netbuf);
            ui_print_incoming_message(remote_nick, netbuf);
        }
    }

    return 0;
}

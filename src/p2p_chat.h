/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       p2p_chat.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Core peer-to-peer chat logic: nickname handshake and
 *      the main event loop using select() to multiplex
 *      between standard input and the network socket.
 *
 *  Usage:
 *      After establishing a TCP connection (sockfd), call
 *      p2p_chat_run() with the local nickname.
 *
 * ===========================================================
 */

#ifndef P2P_CHAT_H
#define P2P_CHAT_H

#include "config.h"

typedef struct ChatConfig {
    char nickname[MAX_NICKNAME_LEN];
} ChatConfig;

int p2p_chat_run(int sockfd, ChatConfig *cfg);

#endif /* P2P_CHAT_H */

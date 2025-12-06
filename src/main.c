/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       main.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Entry point for the peer-to-peer chat application.
 *      Handles command-line argument parsing, network
 *      setup (listener or connector mode), and delegates the
 *      actual chat logic to p2p_chat_run().
 *
 *  Usage:
 *      See README.md or run the binary with -h for usage
 *      instructions.
 *
 * ===========================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "config.h"
#include "network.h"
#include "p2p_chat.h"
#include "ui.h"
#include "utils.h"

typedef enum {
    MODE_NONE = 0,
    MODE_LISTEN,
    MODE_CONNECT
} RunMode;

typedef struct AppConfig {
    RunMode mode;
    char    host[256];
    unsigned short port;
    unsigned short listen_port;
    char    nickname[MAX_NICKNAME_LEN];
} AppConfig;

static void init_app_config(AppConfig *cfg)
{
    if (cfg == NULL) {
        return;
    }
    memset(cfg, 0, sizeof(*cfg));
    cfg->mode = MODE_NONE;
}

static void parse_args(int argc, char **argv, AppConfig *cfg)
{
    int opt;

    while ((opt = getopt(argc, argv, "l:c:p:n:h")) != -1) {
        switch (opt) {
        case 'l':
            cfg->mode = MODE_LISTEN;
            if (!parse_port(optarg, &cfg->listen_port)) {
                fatal_error("Invalid listen port: %s", optarg);
            }
            break;
        case 'c':
            cfg->mode = MODE_CONNECT;
            strncpy(cfg->host, optarg, sizeof(cfg->host) - 1);
            cfg->host[sizeof(cfg->host) - 1] = '\0';
            break;
        case 'p':
            if (!parse_port(optarg, &cfg->port)) {
                fatal_error("Invalid port: %s", optarg);
            }
            break;
        case 'n':
            strncpy(cfg->nickname, optarg, sizeof(cfg->nickname) - 1);
            cfg->nickname[sizeof(cfg->nickname) - 1] = '\0';
            break;
        case 'h':
            ui_print_banner();
            ui_print_help(argv[0]);
            exit(EXIT_SUCCESS);
        default:
            ui_print_help(argv[0]);
            exit(EXIT_FAILURE);
        }
    }

    if (cfg->mode == MODE_NONE) {
        fatal_error("You must specify either -l <port> (listen) or -c <host> -p <port> (connect)");
    }

    if (cfg->nickname[0] == '\0') {
        fatal_error("You must specify a nickname with -n <nickname>");
    }

    if (cfg->mode == MODE_LISTEN) {
        if (cfg->listen_port == 0) {
            cfg->listen_port = DEFAULT_LISTEN_PORT;
        }
    } else if (cfg->mode == MODE_CONNECT) {
        if (cfg->host[0] == '\0') {
            fatal_error("You must specify a host with -c <host> in connect mode");
        }
        if (cfg->port == 0) {
            fatal_error("You must specify a port with -p <port> in connect mode");
        }
    }
}

int main(int argc, char **argv)
{
    ui_print_banner();

    AppConfig cfg;
    init_app_config(&cfg);
    parse_args(argc, argv, &cfg);

    int sockfd = -1;

    if (cfg.mode == MODE_LISTEN) {
        ui_print_status("Listening on port %u...", (unsigned)cfg.listen_port);
        int listen_fd = net_listen(cfg.listen_port);
        if (listen_fd < 0) {
            fatal_error("Failed to create listening socket");
        }

        ui_print_status("Waiting for incoming connection...");
        sockfd = net_accept(listen_fd);
        net_close(listen_fd);
        if (sockfd < 0) {
            fatal_error("Failed to accept incoming connection");
        }

        ui_print_status("Connection established with remote peer.");
    } else if (cfg.mode == MODE_CONNECT) {
        ui_print_status("Connecting to %s:%u...", cfg.host, (unsigned)cfg.port);
        sockfd = net_connect(cfg.host, cfg.port);
        if (sockfd < 0) {
            fatal_error("Failed to connect to remote peer");
        }

        ui_print_status("Connection established with remote peer.");
    }

    ChatConfig chat_cfg;
    memset(&chat_cfg, 0, sizeof(chat_cfg));
    strncpy(chat_cfg.nickname, cfg.nickname, sizeof(chat_cfg.nickname) - 1);
    chat_cfg.nickname[sizeof(chat_cfg.nickname) - 1] = '\0';

    int rc = p2p_chat_run(sockfd, &chat_cfg);

    net_close(sockfd);

    return (rc == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}

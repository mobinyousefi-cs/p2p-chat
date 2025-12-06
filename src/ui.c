/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       ui.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of the simple terminal user interface
 *      helpers for the peer-to-peer chat application.
 *
 *  Usage:
 *      See ui.h for the public interface.
 *
 * ===========================================================
 */

#include "ui.h"

#include <stdarg.h>
#include <stdio.h>

#include "config.h"

void ui_print_banner(void)
{
    printf("==============================================\n");
    printf("  %s (v%s)\n", APP_NAME, APP_VERSION);
    printf("  Simple Peer-to-Peer Chat in C\n");
    printf("==============================================\n");
}

void ui_print_help(const char *progname)
{
    printf("Usage: %s [OPTIONS]\n\n", progname);
    printf("Options:\n");
    printf("  -l <port>        Listen on the specified TCP port (listener mode)\n");
    printf("  -c <host>        Connect to remote host (connector mode)\n");
    printf("  -p <port>        Port of remote host (connector mode)\n");
    printf("  -n <nickname>    Nickname to advertise to remote peer\n");
    printf("  -h               Show this help and exit\n\n");
}

void ui_print_status(const char *fmt, ...)
{
    va_list args;
    printf("[peerchat] ");
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

void ui_print_error(const char *fmt, ...)
{
    va_list args;
    fprintf(stderr, "[peerchat][error] ");
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
}

void ui_print_incoming_message(const char *nickname, const char *message)
{
    if (nickname != NULL) {
        printf("%s: %s\n", nickname, message);
    } else {
        printf("%s\n", message);
    }
}

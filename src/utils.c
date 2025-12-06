/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       utils.c
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Implementation of utility functions used throughout
 *      the peer-to-peer chat application.
 *
 *  Usage:
 *      Link this compilation unit with the rest of the
 *      application. See utils.h for the public interface.
 *
 *  Notes:
 *      - Error handling is implemented via fatal_error,
 *        which terminates the process after printing an
 *        informative message to stderr.
 *
 * ===========================================================
 */

#include "utils.h"

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

void fatal_error(const char *fmt, ...)
{
    va_list args;
    fprintf(stderr, "[peerchat][fatal] ");
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
    exit(EXIT_FAILURE);
}

void trim_newline(char *s)
{
    if (s == NULL) {
        return;
    }

    char *p = s;
    while (*p != '\0') {
        ++p;
    }

    while (p > s) {
        --p;
        if (*p == '\n' || *p == '\r') {
            *p = '\0';
        } else {
            break;
        }
    }
}

int parse_port(const char *s, uint16_t *out_port)
{
    if (s == NULL || out_port == NULL) {
        return 0;
    }

    char *endptr = NULL;
    long value = strtol(s, &endptr, 10);

    if (endptr == s || *endptr != '\0') {
        return 0; /* not a pure integer */
    }

    if (value <= 0 || value > 65535) {
        return 0; /* out of valid port range */
    }

    *out_port = (uint16_t)value;
    return 1;
}

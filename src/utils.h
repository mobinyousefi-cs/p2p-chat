/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       utils.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Utility functions shared across multiple modules,
 *      including error handling, string helpers, and small
 *      parsing routines.
 *
 *  Usage:
 *      Include this header and link against utils.c to use
 *      the provided helper functions.
 *
 *  Notes:
 *      - All utilities are designed to have minimal
 *        dependencies and to be side-effect free where
 *        possible.
 *
 * ===========================================================
 */

#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>
#include <stdint.h>

void fatal_error(const char *fmt, ...);
void trim_newline(char *s);
int  parse_port(const char *s, uint16_t *out_port);

#endif /* UTILS_H */

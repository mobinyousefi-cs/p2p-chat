/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       ui.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Declaration of simple terminal user interface helpers
 *      for the peer-to-peer chat application.
 *
 *  Usage:
 *      Use these functions to display banners, status
 *      messages, and incoming chat messages in a consistent
 *      style.
 *
 * ===========================================================
 */

#ifndef UI_H
#define UI_H

void ui_print_banner(void);
void ui_print_help(const char *progname);
void ui_print_status(const char *fmt, ...);
void ui_print_error(const char *fmt, ...);
void ui_print_incoming_message(const char *nickname, const char *message);

#endif /* UI_H */

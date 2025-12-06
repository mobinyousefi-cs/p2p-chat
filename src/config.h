/*
 * ===========================================================
 *  Project:    Peer-to-Peer Chat Application in C
 *  File:       config.h
 *  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
 *  Created:    2025-12-06
 *  Updated:    2025-12-06
 *  License:    MIT License (see LICENSE file for details)
 * ===========================================================
 *
 *  Description:
 *      Global compile-time configuration constants for the
 *      peer-to-peer chat application.
 *
 *  Usage:
 *      Include this header in modules that require access to
 *      shared configuration values such as buffer sizes or
 *      application metadata.
 *
 *  Notes:
 *      - Keep this header focused on simple constants.
 *      - Do not introduce heavy dependencies here.
 *
 * ===========================================================
 */

#ifndef CONFIG_H
#define CONFIG_H

#define APP_NAME        "Peer-to-Peer Chat"
#define APP_VERSION     "1.0.0"

#define MAX_NICKNAME_LEN  32
#define MAX_MESSAGE_LEN   1024

#define DEFAULT_LISTEN_PORT 5000

#endif /* CONFIG_H */

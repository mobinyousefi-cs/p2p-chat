# Peer-to-Peer Chat Application in C

A minimal yet robust peer-to-peer chat application written in C, designed for direct communication between two users over TCP without a central server.

Each peer runs the same executable. One peer listens on a TCP port, while the other connects to it. After a short nickname handshake, both sides can exchange messages interactively in the terminal.

---

## Project Overview

* **Language:** C (C11)
* **Paradigm:** Modular, structured programming
* **Domain:** Network programming (TCP sockets), CLI tools
* **Key Concepts:**

  * Peer-to-peer communication (direct connection, no central server)
  * TCP/IP sockets (POSIX)
  * Non-blocking, multiplexed I/O using `select(2)`
  * Clean separation of concerns (network, UI, core chat logic, utilities)

This project is intended as a clean, didactic reference implementation suitable for advanced C programming courses and portfolio use.

---

## Features

* Direct, encrypted-free P2P chat (for educational clarity)
* Single binary; both peers run the same executable
* Nickname handshake so each peer sees who they are talking to
* Line-based messaging with graceful handling of disconnects
* Non-blocking event loop using `select()` over:

  * Standard input (user typing), and
  * TCP socket (remote peer)
* Structured, well-documented C code with professional headers and MIT license

> NOTE: This project is intentionally **not** encrypted, to keep the code readable and focused on core networking concepts. It is not suitable for sensitive or production traffic.

---

## Repository Structure

```text
p2p-chat/
├── LICENSE
├── Makefile
├── README.md
└── src/
    ├── config.h
    ├── main.c
    ├── network.c
    ├── network.h
    ├── p2p_chat.c
    ├── p2p_chat.h
    ├── ui.c
    ├── ui.h
    ├── utils.c
    └── utils.h
```

* `main.c` — CLI entry point, argument parsing, and high-level orchestration
* `config.h` — Global compile-time configuration constants
* `network.[ch]` — Thin wrapper layer around POSIX sockets (listen, accept, connect, send/receive)
* `p2p_chat.[ch]` — Core chat loop (select-based multiplexer, nickname handshake, message routing)
* `ui.[ch]` — Terminal user interface helpers (banner, prompts, formatted output)
* `utils.[ch]` — Small utilities (error handling, string helpers, parsing)

---

## Build Instructions

### Prerequisites

* A POSIX-like environment (Linux, macOS, WSL, etc.)
* `gcc` or `clang` with C11 support
* Standard POSIX socket headers and libraries

### Build

From the project root:

```bash
make
```

This will produce the `peerchat` executable in the project root.

To clean build artifacts:

```bash
make clean
```

---

## Usage

The application supports two basic modes:

1. **Listener peer** (waits for incoming connection)
2. **Connector peer** (connects to the listener)

Both peers must choose a nickname.

### Listener Peer

Start the first peer as a listener:

```bash
./peerchat -l 5000 -n Alice
```

* `-l <port>` — listen on the given TCP port
* `-n <nickname>` — your nickname, shown to the other peer

### Connector Peer

On a second machine (or the same machine in another terminal), connect:

```bash
./peerchat -c 127.0.0.1 -p 5000 -n Bob
```

* `-c <host>` — hostname or IP address of the listener peer
* `-p <port>` — TCP port of the listener peer
* `-n <nickname>` — your nickname

If the peers are on different machines in the same LAN, replace `127.0.0.1` with the listener's LAN IP.

---

## Example Session

**Terminal 1 (Alice):**

```bash
$ ./peerchat -l 5000 -n Alice
[peerchat] Listening on port 5000...
[peerchat] Waiting for incoming connection...
[peerchat] Connection established with remote peer.
[peerchat] You are known as: Alice
[peerchat] Remote peer is: Bob

Bob: Hi Alice! 👋
Alice> Hey Bob, I can see your messages!
Bob: Great, the P2P chat works.
Alice> Let's test disconnection handling.
[peerchat] Remote peer disconnected. Exiting chat.
```

**Terminal 2 (Bob):

```bash
$ ./peerchat -c 127.0.0.1 -p 5000 -n Bob
[peerchat] Connecting to 127.0.0.1:5000...
[peerchat] Connection established with remote peer.
[peerchat] You are known as: Bob
[peerchat] Remote peer is: Alice

Alice: Hey Bob, I can see your messages!
Bob> Great, the P2P chat works.
Alice: Let's test disconnection handling.
[peerchat] Local user requested termination (EOF). Exiting chat.
```

Exit the chat by sending EOF (Ctrl+D on Unix-like systems) or closing the terminal.

---

## Command-Line Options

```text
Usage: peerchat [OPTIONS]

Options:
  -l <port>        Listen on the specified TCP port (listener mode)
  -c <host>        Connect to remote host (connector mode)
  -p <port>        Port of remote host (connector mode)
  -n <nickname>    Nickname to advertise to remote peer
  -h               Show help and exit
```

Constraints:

* Exactly one of `-l` or `-c` must be specified.
* `-p` is required in connector mode.
* `-n` is always required.

---

## Implementation Notes

### 1. Networking Layer (`network.[ch]`)

* Uses standard POSIX sockets (`socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`, `close`).
* Provides small wrappers for:

  * `net_listen(port)` — create/bind/listen on a TCP socket
  * `net_accept(listen_fd)` — accept a single incoming connection
  * `net_connect(host, port)` — connect to a remote host
  * `net_send_all(sockfd, buf, len)` — ensure all bytes are sent
  * `net_recv_line(sockfd, buf, maxlen)` — receive a single `\n`-terminated line

### 2. Core Chat Loop (`p2p_chat.[ch]`)

* After TCP connection is established, both peers:

  1. Send their nickname as a line.
  2. Receive the remote nickname.
* The main loop uses `select()` to multiplex between:

  * `STDIN_FILENO` (local user input) and
  * `sockfd` (remote peer messages).
* Local user messages are read with `fgets`, stripped of trailing newline, and sent with a terminating `\n`.
* Remote messages are printed with a `"<remote_nickname>: <message>"` prefix.
* Disconnection is detected when `recv` returns 0 (peer closed connection).

### 3. UI Helpers (`ui.[ch]`)

* Prints a banner and lightweight status messages with a consistent prefix.
* Provides helper functions for:

  * `ui_print_banner()`
  * `ui_print_help()`
  * `ui_print_status()`
  * `ui_print_error()`
  * `ui_print_incoming_message(peer, msg)`

### 4. Utilities (`utils.[ch]`)

* Shared helpers:

  * `fatal_error(...)` — print message to stderr and exit
  * `trim_newline(char *s)` — remove `\n` and `\r` at end of string
  * `parse_port(const char *s)` — robust integer parsing for ports

---

## Portability

This code targets POSIX environments and assumes availability of:

* `<sys/types.h>`
* `<sys/socket.h>`
* `<netinet/in.h>`
* `<arpa/inet.h>`
* `<netdb.h>`
* `<unistd.h>`

For pure Windows support, a small adaptation layer around Winsock (e.g., `WSAStartup`, `closesocket`) is required.

---

## Security Considerations

This project is an educational example and omits several production-grade concerns:

* No encryption (no TLS/SSL)
* No authentication (anyone who can reach the port can connect)
* No input sanitization beyond simple line limits
* No protection against DoS or malformed packets

Use it strictly for learning and experimentation on trusted networks.

---

## License

This project is released under the **MIT License**. See the `LICENSE` file for details.

---

## Author

* **Author:** Mobin Yousefi
* **GitHub:** [https://github.com/mobinyousefi-cs](https://github.com/mobinyousefi-cs)

You can freely extend this project, add features such as logging, chat history, multi-peer support, or encryption, and publish improved versions under the same license.

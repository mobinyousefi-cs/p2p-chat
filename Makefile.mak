# ===========================================================
#  Project:    Peer-to-Peer Chat Application in C
#  File:       Makefile
#  Author:     Mobin Yousefi (GitHub: github.com/mobinyousefi-cs)
#  Created:    2025-12-06
#  Updated:    2025-12-06
#  License:    MIT License (see LICENSE file for details)
# ===========================================================
#
#  Description:
#      Build system for the peerchat executable.
#
#  Usage:
#      make        # build the project
#      make clean  # remove build artifacts
#
#  Notes:
#      - Uses gcc by default; override CC if needed.
#      - Assumes a POSIX environment with standard socket headers.
#
# ===========================================================

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -pedantic -O2
LDFLAGS :=

SRC_DIR := src
OBJ_DIR := build
BIN     := peerchat

SRCS := \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/config.h \
	$(SRC_DIR)/network.c \
	$(SRC_DIR)/p2p_chat.c \
	$(SRC_DIR)/ui.c \
	$(SRC_DIR)/utils.c

OBJS := $(OBJ_DIR)/main.o \
	$(OBJ_DIR)/network.o \
	$(OBJ_DIR)/p2p_chat.o \
	$(OBJ_DIR)/ui.o \
	$(OBJ_DIR)/utils.o

.PHONY: all clean dirs

all: dirs $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

dirs:
	mkdir -p $(OBJ_DIR)

clean:
	$(RM) -r $(OBJ_DIR) $(BIN)

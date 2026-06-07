# Makefile for algorithm-guide networking examples
#
# Requires a Windows cross-compiler (e.g. MinGW) or native MSVC.
# On MinGW: make CC=x86_64-w64-mingw32-gcc

CC      ?= gcc
CFLAGS  ?= -Wall -Wextra
LDFLAGS ?= -lws2_32

TARGETS = udp_client tcp_client tcp_server udp_server

.PHONY: all clean

all: $(TARGETS)

udp_client: udp_client.c net_common.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

tcp_client: tcp_client.c net_common.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

tcp_server: tcp_server.c net_common.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

udp_server: udp_server.c net_common.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

clean:
	rm -f $(TARGETS) *.exe

CC ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -Wpedantic -Werror -O2 -Iinclude
SRCS = src/bsp_ringbuf.c src/bsp_crc16.c src/bsp_pid.c src/bsp_filter.c src/bsp_timer.c

.PHONY: test clean

test:
	$(CC) $(CFLAGS) $(SRCS) tests/test_bsp_core.c -lm -o test_bsp_core
	./test_bsp_core

clean:
	rm -f test_bsp_core test_bsp_core.exe

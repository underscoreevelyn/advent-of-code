# FANCY MAKEFILE IS HERE!!!!!!!
# (i read the make manual this time)

CC=clang
CFLAGS=-Wall -g

all: $(patsubst %.c,%,$(wildcard day*.c))

# admittedly this requires you to have ripgrep installed but that's fine
%: %.c common.c
	$(CC) $(CFLAGS) $(shell head -n 1 $< | rg '^// (.+)' -r '$$1') $< -o $@


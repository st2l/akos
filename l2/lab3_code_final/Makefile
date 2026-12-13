CC = gcc
CFLAGS = -Wall -Wextra -g

objects = $(patsubst %.c,%.o,$(wildcard *.c)) \
          $(patsubst %.s,%.o,$(wildcard *.s))

lab3: $(objects)
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -MMD -c $< -o $@

%.o: %.s
	$(CC) -c $< -o $@

include $(wildcard *.d)

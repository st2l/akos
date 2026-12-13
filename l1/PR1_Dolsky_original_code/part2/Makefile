NASM   := nasm

CC     := gcc
CFLAGS := -std=c17 -Wall -Wextra -Wpedantic -Wconversion -O0 -g

.PHONY: all run clean

all: lab_part2

lab_part2: main.c solve.o
	$(CC) $(CFLAGS) $^ -o $@

solve.o: solve.asm
	$(NASM) -f elf64 -g -F dwarf $< -o $@

run: lab_part2
	./lab_part2

clean:
	rm -f lab_part2 solve.o

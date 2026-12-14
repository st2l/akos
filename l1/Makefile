.PHONY: all clean
all: part1/task9 part2/lab

part1/task9.o: part1/task9.asm
	nasm -f elf64 -g -F dwarf $< -o $@
part1/task9: part1/task9.o
	ld -o $@ $<
part2/solve.o: part2/solve.asm
	nasm -f elf64 -g -F dwarf $< -o $@
part2/main.o: part2/main.c
	gcc -std=c11 -Wall -Wextra -g -O0 -c $< -o $@
part2/lab: part2/main.o part2/solve.o
	gcc -g -o $@ $^
clean:
	rm -f part1/task9 part1/task9.o part2/lab part2/main.o part2/solve.o

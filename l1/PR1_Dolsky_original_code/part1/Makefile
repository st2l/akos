NASM   := nasm
LD     := ld
PYTHON := python3

TARGETS := task9

.PHONY: all run check clean

all: $(TARGETS)

task9: task9.asm
	$(NASM) -f elf64 -g -F dwarf $< -o $@.o
	$(LD) $@.o -o $@

run: all
	@./task9

check: task9
	$(PYTHON) check_all.py ./task9

clean:
	rm -f $(TARGETS) $(addsuffix .o,$(TARGETS))

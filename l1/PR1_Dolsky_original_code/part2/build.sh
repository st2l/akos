set -euo pipefail

cd "$(dirname "$0")"
CFLAGS=(-std=c17 -Wall -Wextra -Wpedantic -Wconversion -O0 -g)
echo "== Ассемблирование модуля Intel (NASM) =="
nasm -f elf64 -g -F dwarf solve.asm -o solve.o
echo "== Компиляция C и компоновка =="
gcc "${CFLAGS[@]}" main.c solve.o -o lab_part2
echo
./lab_part2

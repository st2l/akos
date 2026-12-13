set -euo pipefail

cd "$(dirname "$0")"
echo "== Сборка Intel-версии (NASM) =="
nasm -f elf64 -g -F dwarf task9.asm -o task9.o
ld task9.o -o task9
echo
echo "== Запуск Intel-версии: слово 0xA5A5, ответ =="
./task9

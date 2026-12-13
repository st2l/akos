"""Исчерпывающая проверка программы части 1 на всех 65 536 входных словах.
Для каждого значения слова оно записывается прямо в исполняемый файл
(по смещению переменной input_word), программа запускается, и её вывод
сравнивается с эталонным числом смен бита, вычисленным на Python.
Запуск:  python3 check_all.py [путь_к_task9]
"""

from __future__ import annotations
import subprocess
import sys
from pathlib import Path

def reference_transitions(word: int) -> int:
    """Эталонное число смен бита: количество пар соседних битов, которые различаются."""
    return sum(((word >> i) & 1) != ((word >> (i + 1)) & 1) for i in range(15))

def find_file_offset(binary: Path, symbol: str) -> int:
    """Смещение символа в файле: Offset(секции) + (Vaddr символа − Address секции)."""
    nm = subprocess.run(["nm", str(binary)], capture_output=True, text=True, check=True).stdout
    vaddr = int(next(l for l in nm.splitlines() if l.endswith(f" {symbol}")).split()[0], 16)
    readelf = subprocess.run(
        ["readelf", "-S", "-W", str(binary)], capture_output=True, text=True, check=True
    ).stdout
    for line in readelf.splitlines():
        parts = line.split()
        if ".data" in parts and "PROGBITS" in parts:
            i = parts.index("PROGBITS")
            sec_addr, sec_off = int(parts[i + 1], 16), int(parts[i + 2], 16)
            return sec_off + (vaddr - sec_addr)
    raise SystemExit(f"секция .data не найдена в {binary}")

def main() -> int:
    binary = Path(sys.argv[1] if len(sys.argv) > 1 else "task9").resolve()
    offset = find_file_offset(binary, "input_word")
    original = binary.read_bytes()
    for word in range(1 << 16):
        patched = bytearray(original)
        patched[offset : offset + 2] = word.to_bytes(2, "little")
        binary.write_bytes(patched)
        out = subprocess.run([str(binary)], capture_output=True, text=True).stdout.strip()
        if out != str(reference_transitions(word)):
            print(f"ОШИБКА: word=0x{word:04X}: программа='{out}', эталон={reference_transitions(word)}")
            binary.write_bytes(original)
            return 1
    binary.write_bytes(original)
    print(f"OK: все {1 << 16} значений совпали с эталоном")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())

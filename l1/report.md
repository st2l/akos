# Практическая работа № 1

**Знакомство с ассемблером и разноязыковыми программами**  
Дольский С. А., БИБ244 · Вариант 9 · Linux x86-64

## 1. Цель работы

Изучить структуру программы на ассемблере, работу с регистрами и памятью, сборку и связывание модулей на C и ассемблере.

## 2. Часть 1. Подсчёт смен битов

Дано 16-битное слово. Требуется посчитать количество переходов между соседними битами (0 → 1 и 1 → 0) и записать результат в отдельную переменную.

В секции `.data` объявлены `input_word` (слово) и `result` (байт). Биты просматриваются от младшего к старшему. В EAX хранится предыдущий бит, в R8D — текущий, в EBX — оставшиеся биты, в ECX — число переходов, в EDX — число оставшихся сравнений. Для 16 бит нужно 15 сравнений. Если биты различаются, ECX увеличивается. В конце CL записывается в `result`, после чего программа завершается системным вызовом `exit` с кодом 0.

### Сборка и отладка

Команды для выполнения из каталога `l1` на Linux с NASM и GDB:

```sh
nasm -f elf64 -g -F dwarf part1/task9.asm -o part1/task9.o
ld -o part1/task9 part1/task9.o
gdb -q ./part1/task9
```

```gdb
set disassembly-flavor intel
break _start
break finished
run
x/1xh &input_word
disassemble /r _start, finished
si 6
info registers eax ebx ecx edx r8d
continue
x/1ub &result
info registers eax ebx ecx edx
continue
```

Для наблюдения отдельных итераций можно повторять `si` и `info registers`. Входное слово изменяется в исходнике или в GDB командой `set {unsigned short}&input_word = 0xAAAA` после остановки на `_start`.

### Контрольные значения

Расчётная трассировка состояния после указанных итераций для `0xA5A5` (1010 0101 1010 0101):

| Итерация | EBX (hex) | EAX | ECX | EDX |
|---:|---:|---:|---:|---:|
| 0 | 52D2 | 1 | 0 | 15 |
| 1 | 2969 | 0 | 1 | 14 |
| 2 | 14B4 | 1 | 2 | 13 |
| 3 | 0A5A | 0 | 3 | 12 |
| 4 | 052D | 0 | 3 | 11 |
| 8 | 0052 | 1 | 6 | 7 |
| 12 | 0005 | 0 | 9 | 3 |
| 15 | 0000 | 1 | 12 | 0 |

Ожидаемое содержимое `result` — 12; это значение также прочитано из памяти в точке `finished` при контрольной сборке эквивалентных инструкций. Для `0x0000` и `0xFFFF` результат равен 0, для `0xAAAA` и `0x5555` — 15, для `0x8000` и `0x0001` — 1. Максимальное значение 15 помещается в байт. Модель цикла проверена на всех 65 536 входных словах сравнением с количеством единиц в `(x ^ (x >> 1)) & 0x7FFF`; несовпадений нет.

## 3. Часть 2. Поэлементный максимум

Создаются три массива одинаковой длины из беззнаковых 32-битных чисел. Два первых заполняются случайными числами, третий содержит максимум элементов с одинаковыми индексами: `C[i] = max(A[i], B[i])`.

Размер и границы диапазона передаются через аргументы командной строки. C-модуль проверяет ввод, выделяет память, генерирует числа с помощью `rand()`, выводит массивы и вызывает функцию `max_elements`. Ширина диапазона вычисляется в 64-битном типе, поэтому допустим диапазон от 0 до 4294967295. Искусственного ограничения размера нет; проверяются переполнение размера выделения и результат `malloc`.

В соответствии с System V AMD64 ABI в RDI передаётся длина, в RSI и RDX — адреса входных массивов, в RCX — адрес результата. RAX используется как индекс; множитель 4 соответствует размеру `uint32_t`. R8D и R9D содержат сравниваемые элементы. Переход `jae` выполняет беззнаковое сравнение. Функция записывает больший элемент в выходной массив и возвращается после обработки всех элементов.

### Сборка и запуск

```sh
nasm -f elf64 -g -F dwarf part2/solve.asm -o part2/solve.o
gcc -std=c11 -Wall -Wextra -g -O0 -c part2/main.c -o part2/main.o
gcc -g part2/main.o part2/solve.o -o part2/lab
./part2/lab 6 10 99
./part2/lab 4 7 7
./part2/lab 8 0 4294967295
```

Пример вывода контрольной сборки C-модуля с ассемблерным объектным файлом, полученным из эквивалентной записи тех же инструкций:

```text
A: 14 38 34 39 32 96
B: 17 64 78 50 37 16
C: 17 64 78 50 37 96
```

При диапазоне [7, 7] все три массива содержат четыре семёрки. При проверке шести сценариев (1, 4, 6, 8, 64 и 1000 элементов) каждый результат совпал с максимумом соответствующей пары. Четыре некорректных набора аргументов отклонены.

### Отладка

Команды для повторения проверки:

```sh
gdb -q --args ./part2/lab 4 7 7
```

```gdb
set disassembly-flavor intel
break max_elements
run
info registers rdi rsi rdx rcx
x/4uw $rsi
x/4uw $rdx
set $out = $rcx
disassemble /r max_elements
si 5
info registers rax r8d r9d
finish
x/4uw $out
continue
```

Расчётное состояние на входе: RDI = 4, RSI, RDX и RCX содержат адреса массивов. В первой итерации RAX = 0, R8D = R9D = 7 после загрузки элементов; после записи `C[0] = 7`, затем RAX увеличивается до 1. Перед возвратом RAX = 4, ожидаемое содержимое выходного массива — `7 7 7 7`.

## 4. Заключение

Реализованы обе основные задачи варианта 9. Первая сохраняет количество смен битов в памяти, вторая вычисляет поэлементный максимум в отдельном ассемблерном модуле. Контрольные проверки алгоритмов не выявили расхождений.

**Статус проверки:** в доступном окружении отсутствуют NASM и GDB. Для контрольной сборки обеих программ использовался GNU assembler: директивы адаптированы, вычислительные инструкции сохранены. Первая программа проверена моделью и чтением памяти через ptrace, вторая — компиляцией C и проверкой вывода. Сборка NASM и сеанс GDB ещё не выполнены. Приведённые команды NASM/GDB предназначены для самостоятельного выполнения, а таблицы регистров являются расчётными, не записью сеанса отладчика.

## Приложение. Исходный код

### part1/task9.asm

```asm
global _start, input_word, result, finished

section .data
    input_word dw 0xA5A5
    result db 0

section .text
_start:
    movzx ebx, word [rel input_word]
    mov eax, ebx
    and eax, 1
    shr ebx, 1
    xor ecx, ecx
    mov edx, 15

.check_pair:
    mov r8d, ebx
    and r8d, 1
    cmp eax, r8d
    je .same
    inc ecx
.same:
    mov eax, r8d
    shr ebx, 1
    dec edx
    jnz .check_pair
    mov [rel result], cl

finished:
    mov eax, 60
    xor edi, edi
    syscall

section .note.GNU-stack noalloc noexec nowrite progbits
```

### part2/main.c

```c
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void max_elements(size_t n, const uint32_t *a, const uint32_t *b, uint32_t *c);

static int parse_uint(const char *s, uintmax_t *value)
{
    char *end;
    if (*s < '0' || *s > '9') return 0;
    errno = 0;
    *value = strtoumax(s, &end, 10);
    return errno == 0 && *end == '\0';
}

static uint32_t random_u32(void)
{
    uint32_t x = (uint32_t)rand() & 0x7fff;
    x = (x << 15) | ((uint32_t)rand() & 0x7fff);
    return (x << 2) | ((uint32_t)rand() & 3);
}

static void print_array(const char *name, const uint32_t *a, size_t n)
{
    printf("%s:", name);
    for (size_t i = 0; i < n; ++i) printf(" %" PRIu32, a[i]);
    putchar('\n');
}

int main(int argc, char **argv)
{
    uintmax_t size, min, max;
    if (argc != 4 || !parse_uint(argv[1], &size) ||
        !parse_uint(argv[2], &min) || !parse_uint(argv[3], &max) ||
        size == 0 || size > SIZE_MAX / sizeof(uint32_t) ||
        min > max || max > UINT32_MAX) {
        fprintf(stderr, "Usage: %s n min max (0 <= min <= max <= UINT32_MAX)\n", argv[0]);
        return 1;
    }

    size_t n = (size_t)size;
    uint32_t *a = malloc(n * sizeof *a);
    uint32_t *b = malloc(n * sizeof *b);
    uint32_t *c = malloc(n * sizeof *c);
    if (!a || !b || !c) {
        fprintf(stderr, "Allocation failed\n");
        free(a); free(b); free(c);
        return 1;
    }

    srand((unsigned)time(NULL));
    uint64_t width = (uint64_t)max - min + 1;
    for (size_t i = 0; i < n; ++i) {
        a[i] = (uint32_t)(min + random_u32() % width);
        b[i] = (uint32_t)(min + random_u32() % width);
    }
    print_array("A", a, n);
    print_array("B", b, n);
    max_elements(n, a, b, c);
    print_array("C", c, n);
    free(a); free(b); free(c);
    return 0;
}
```

### part2/solve.asm

```asm
global max_elements

section .text
max_elements:
    xor eax, eax
    test rdi, rdi
    jz .done
.loop:
    mov r8d, [rsi + rax*4]
    mov r9d, [rdx + rax*4]
    cmp r8d, r9d
    jae .store
    mov r8d, r9d
.store:
    mov [rcx + rax*4], r8d
    inc rax
    cmp rax, rdi
    jb .loop
.done:
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
```

### Makefile

```make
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
```

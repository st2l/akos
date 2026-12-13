#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <windows.h>

void max_elements(size_t n, const uint32_t *a, const uint32_t *b, uint32_t *out);

#define LINE_BUF 64

static int read_line(char *buf, size_t size)
{
    size_t len;
    if (fgets(buf, (int)size, stdin) == NULL) {
        return 0;
    }
    len = strlen(buf);
    if (len > 0 && buf[len - 1] != '\n') {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return -1;
    }
    return 1;
}

static size_t prompt_size(const char *prompt)
{
    char buf[LINE_BUF];
    char *end = NULL;
    unsigned long long value;
    for (;;) {
        int rc;
        printf("%s", prompt);
        rc = read_line(buf, sizeof buf);
        if (rc == 0) {
            exit(EXIT_SUCCESS);
        }
        if (rc < 0) {
            fputs("Строка слишком длинная, попробуйте ещё раз.\n", stderr);
            continue;
        }
        value = strtoull(buf, &end, 10);
        if (end == buf || (*end != '\n' && *end != '\0') || value == 0 || buf[0] == '-') {
            fputs("Нужно ввести натуральное число (например, 10).\n", stderr);
            continue;
        }
        if (value > SIZE_MAX) {
            fputs("Это число слишком велико для данной платформы.\n", stderr);
            continue;
        }
        return (size_t)value;
    }
}

static uint32_t prompt_bound(const char *prompt, uint32_t fallback)
{
    char buf[LINE_BUF];
    char *end = NULL;
    unsigned long long value;
    for (;;) {
        int rc;
        printf("%s", prompt);
        rc = read_line(buf, sizeof buf);
        if (rc == 0) {
            exit(EXIT_SUCCESS);
        }
        if (rc < 0) {
            fputs("Строка слишком длинная, попробуйте ещё раз.\n", stderr);
            continue;
        }
        if (buf[0] == '\n') {
            return fallback;
        }
        value = strtoull(buf, &end, 10);
        if (end == buf || (*end != '\n' && *end != '\0') || value > UINT32_MAX || buf[0] == '-') {
            fputs("Нужно число от 0 до 4294967295.\n", stderr);
            continue;
        }
        return (uint32_t)value;
    }
}

static uint32_t random_u32(void)
{
    uint32_t acc = 0;
    int shift = 0;
    while (shift < 32) {
        acc |= (uint32_t)((unsigned)rand() & 0x7FFFu) << shift;
        shift += 15;
    }
    return acc;
}

static void fill_random(uint32_t *arr, size_t n, uint32_t lo, uint32_t hi)
{
    const uint64_t width = (uint64_t)hi - lo + 1;
    size_t i;
    for (i = 0; i < n; ++i) {
        arr[i] = lo + (uint32_t)(random_u32() % width);
    }
}

static const char *plural_elements(size_t n)
{
    const unsigned rem100 = (unsigned)(n % 100u);
    const unsigned rem10 = (unsigned)(n % 10u);
    if (rem100 >= 11 && rem100 <= 14) {
        return "элементов";
    }
    if (rem10 == 1) {
        return "элемент";
    }
    if (rem10 >= 2 && rem10 <= 4) {
        return "элемента";
    }
    return "элементов";
}

static void print_array(const char *title, const uint32_t *arr, size_t n)
{
    size_t i;
    printf("%s (%" PRIu64 " %s):\n", title, (uint64_t)n, plural_elements(n));
    for (i = 0; i < n; ++i) {
        printf("%11" PRIu32, arr[i]);
        if ((i + 1) % 6 == 0 || i + 1 == n) {
            putchar('\n');
        }
    }
}

static uint32_t *alloc_array(size_t n)
{
    uint32_t *p = (uint32_t *)calloc(n, sizeof *p);
    if (p == NULL) {
        fprintf(stderr, "Не удалось выделить память под %llu элементов.\n", (unsigned long long)n);
        exit(EXIT_FAILURE);
    }
    return p;
}

int main(void)
{
    size_t n;
    uint32_t lo, hi;
    uint32_t *a, *b, *c;
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    srand((unsigned)time(NULL));
    puts("Практическая работа № 1, часть 2, вариант 9 (Windows, clang-cl + lld-link + MSVC CRT).");
    puts("Третий массив = поэлементный максимум первого и второго массивов.\n");
    n = prompt_size("Введите размер массивов (натуральное число): ");
    puts("Задайте диапазон случайных значений [min, max].");
    puts("Пустой ввод означает минимум 0 и максимум 4294967295.");
    lo = prompt_bound("Минимальное значение: ", 0);
    hi = prompt_bound("Максимальное значение: ", UINT32_MAX);
    while (lo > hi) {
        puts("Минимум не может быть больше максимума, повторите ввод.");
        lo = prompt_bound("Минимальное значение: ", 0);
        hi = prompt_bound("Максимальное значение: ", UINT32_MAX);
    }
    a = alloc_array(n);
    b = alloc_array(n);
    c = alloc_array(n);
    fill_random(a, n, lo, hi);
    fill_random(b, n, lo, hi);
    max_elements(n, a, b, c);
    putchar('\n');
    print_array("Массив A", a, n);
    print_array("Массив B", b, n);
    print_array("Массив C (результат)", c, n);
    free(a);
    free(b);
    free(c);
    return EXIT_SUCCESS;
}

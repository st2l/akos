#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <time.h>
#include "solve.h"

static void print_array(const char *name, const uint32_t *a, size_t n)
{
    printf("%s:", name);
    for (size_t i = 0; i < n; i++)
        printf(" %" PRIu32, a[i]);
    putchar('\n');
}

int main(void)
{
    size_t n;
    uint32_t lo, hi;
    printf("n min max: ");
    if (scanf("%zu %" SCNu32 " %" SCNu32, &n, &lo, &hi) != 3 ||
        n == 0 || lo > hi)
        return 1;

    uint32_t *a = calloc(n, sizeof *a);
    uint32_t *b = calloc(n, sizeof *b);
    uint32_t *c = calloc(n, sizeof *c);
    if (!a || !b || !c) {
        free(a);
        free(b);
        free(c);
        return 1;
    }

    srand((unsigned)time(NULL));
    uint64_t width = (uint64_t)hi - lo + 1;
    for (size_t i = 0; i < n; i++) {
        uint32_t x = ((uint32_t)rand() << 16) | (rand() & 65535u);
        uint32_t y = ((uint32_t)rand() << 16) | (rand() & 65535u);
        a[i] = lo + x % width;
        b[i] = lo + y % width;
    }
    max_elements(n, a, b, c);
    print_array("A", a, n);
    print_array("B", b, n);
    print_array("Maximum values", c, n);
    free(a);
    free(b);
    free(c);
    return 0;
}

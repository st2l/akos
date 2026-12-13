#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void max_elements(size_t n, const uint32_t *a, const uint32_t *b, uint32_t *out);

static uint32_t random_u32(void)
{
    return ((uint32_t)rand() << 17) | ((uint32_t)rand() << 2) | (uint32_t)(rand() & 3);
}

static void print_array(const char *label, const uint32_t *a, size_t n)
{
    printf("%s:", label);
    for (size_t i = 0; i < n; ++i) {
        printf(" %" PRIu32, a[i]);
    }
    putchar('\n');
}

int main(void)
{
    size_t n;
    uint32_t lo, hi;
    uint32_t *a, *b, *c;

    srand((unsigned)time(NULL));

    printf("n min max: ");
    if (scanf("%zu %" SCNu32 " %" SCNu32, &n, &lo, &hi) != 3 || n == 0 || lo > hi) {
        return 0;
    }

    a = calloc(n, sizeof *a);
    b = calloc(n, sizeof *b);
    c = calloc(n, sizeof *c);
    if (a == NULL || b == NULL || c == NULL) {
        free(a);
        free(b);
        free(c);
        return 1;
    }

    const uint64_t width = (uint64_t)hi - lo + 1;
    for (size_t i = 0; i < n; ++i) {
        a[i] = lo + (uint32_t)(random_u32() % width);
        b[i] = lo + (uint32_t)(random_u32() % width);
    }

    max_elements(n, a, b, c);

    print_array("A", a, n);
    print_array("B", b, n);
    print_array("C", c, n);

    free(a);
    free(b);
    free(c);
    return 0;
}

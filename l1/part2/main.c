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

#include "algoritmos.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned checks;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
    fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
    exit(EXIT_FAILURE); } } while (0)

static int compare(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static void functional(void) {
    int a[] = {9, -1, 5, 5, 3}, want[] = {-1, 3, 5, 5, 9};
    int b[5];
    memcpy(b, a, sizeof a);
    size_t idx = 99;
    CHECK(alg_linear_find(a, 5, 5, &idx) == ALG_OK && idx == 2);
    CHECK(alg_merge_sort(a, 5) == ALG_OK && memcmp(a, want, sizeof a) == 0);
    CHECK(alg_insertion_sort(b, 5) == ALG_OK && memcmp(b, want, sizeof b) == 0);
    CHECK(alg_binary_find(a, 5, 5, &idx) == ALG_OK && idx == 2);
    CHECK(alg_binary_find(a, 5, 0, &idx) == ALG_NOT_FOUND && idx == 2);
    CHECK(alg_gcd(48, 18) == 6);
    uint64_t result = 0;
    CHECK(alg_lcm(21, 6, &result) == ALG_OK && result == 42);
    CHECK(alg_fibonacci(10, &result) == ALG_OK && result == 55);
    CHECK(alg_is_prime(97));
    CHECK(!alg_is_prime(99));
    alg_stack *s = NULL;
    int value = -1;
    CHECK(alg_stack_create(&s) == ALG_OK);
    CHECK(alg_stack_size(s) == 0);
    CHECK(alg_stack_push(s, 10) == ALG_OK);
    CHECK(alg_stack_push(s, 20) == ALG_OK);
    CHECK(alg_stack_peek(s, &value) == ALG_OK && value == 20);
    CHECK(alg_stack_size(s) == 2);
    CHECK(alg_stack_pop(s, &value) == ALG_OK && value == 20);
    CHECK(alg_stack_pop(s, &value) == ALG_OK && value == 10);
    CHECK(alg_stack_pop(s, &value) == ALG_EMPTY && value == 10);
    alg_stack_destroy(s);
}

static void adversarial(void) {
    int a = 42;
    size_t idx = 77;
    CHECK(alg_linear_find(NULL, 0, 0, &idx) == ALG_NOT_FOUND && idx == 77);
    CHECK(alg_binary_find(NULL, 0, 0, &idx) == ALG_NOT_FOUND && idx == 77);
    CHECK(alg_linear_find(NULL, 1, 0, &idx) == ALG_INVALID);
    CHECK(alg_binary_find(&a, 1, 42, NULL) == ALG_INVALID);
    CHECK(alg_insertion_sort(NULL, 0) == ALG_OK);
    CHECK(alg_merge_sort(NULL, 0) == ALG_OK);
    CHECK(alg_insertion_sort(NULL, 1) == ALG_INVALID);
    CHECK(alg_merge_sort(NULL, 1) == ALG_INVALID);
    CHECK(alg_binary_find(&a, 1, 42, &idx) == ALG_OK && idx == 0);
    CHECK(alg_merge_sort(&a, 1) == ALG_OK && a == 42);
    if (sizeof(int) > 1) {
        CHECK(alg_merge_sort(&a, SIZE_MAX) == ALG_OVERFLOW);
        CHECK(alg_insertion_sort(&a, SIZE_MAX) == ALG_OVERFLOW);
        CHECK(alg_linear_find(&a, SIZE_MAX, 0, &idx) == ALG_OVERFLOW);
        CHECK(alg_binary_find(&a, SIZE_MAX, 0, &idx) == ALG_OVERFLOW);
    }
    uint64_t out = 123;
    CHECK(alg_gcd(0, 0) == 0);
    CHECK(alg_gcd(UINT64_MAX, 0) == UINT64_MAX);
    CHECK(alg_lcm(UINT64_MAX, 2, &out) == ALG_OVERFLOW && out == 123);
    CHECK(alg_lcm(UINT64_MAX, 1, &out) == ALG_OK && out == UINT64_MAX);
    CHECK(alg_lcm(123, 0, &out) == ALG_OK && out == 0);
    CHECK(alg_lcm(1, 1, NULL) == ALG_INVALID);
    CHECK(alg_fibonacci(93, &out) == ALG_OK && out == UINT64_C(12200160415121876738));
    CHECK(alg_fibonacci(94, &out) == ALG_OVERFLOW && out == UINT64_C(12200160415121876738));
    CHECK(alg_fibonacci(UINT_MAX, &out) == ALG_OVERFLOW);
    CHECK(alg_fibonacci(0, &out) == ALG_OK && out == 0);
    CHECK(alg_fibonacci(1, NULL) == ALG_INVALID);
    CHECK(!alg_is_prime(0) && !alg_is_prime(1) && alg_is_prime(2));
    CHECK(alg_is_prime(UINT32_C(4294967291)));
    CHECK(!alg_is_prime(UINT32_MAX));
    CHECK(alg_stack_create(NULL) == ALG_INVALID);
    CHECK(alg_stack_push(NULL, 0) == ALG_INVALID);
    CHECK(alg_stack_peek(NULL, &a) == ALG_INVALID);
    CHECK(alg_stack_pop(NULL, &a) == ALG_INVALID);
    CHECK(alg_stack_size(NULL) == 0);
    alg_stack_destroy(NULL);
    alg_stack *s = NULL;
    CHECK(alg_stack_create(&s) == ALG_OK);
    CHECK(alg_stack_peek(s, &a) == ALG_EMPTY && a == 42);
    CHECK(alg_stack_push(s, INT_MIN) == ALG_OK);
    CHECK(alg_stack_pop(s, NULL) == ALG_INVALID && alg_stack_size(s) == 1);
    CHECK(alg_stack_peek(s, NULL) == ALG_INVALID);
    for (int i = 0; i < 10000; ++i) CHECK(alg_stack_push(s, i) == ALG_OK);
    CHECK(alg_stack_size(s) == 10001);
    for (int i = 9999; i >= 0; --i) CHECK(alg_stack_pop(s, &a) == ALG_OK && a == i);
    CHECK(alg_stack_pop(s, &a) == ALG_OK && a == INT_MIN);
    CHECK(alg_stack_size(s) == 0);
    alg_stack_destroy(s);
}

static uint32_t rng = UINT32_C(123456789);
static uint32_t next_random(void) {
    rng ^= rng << 13;
    rng ^= rng >> 17;
    rng ^= rng << 5;
    return rng;
}

static void differential(void) {
    int a[257], b[257], want[257];
    for (unsigned trial = 0; trial < 600; ++trial) {
        size_t n = next_random() % 258;
        for (size_t i = 0; i < n; ++i) {
            uint32_t r = next_random();
            a[i] = (r % 19 == 0) ? INT_MIN :
                   (r % 17 == 0) ? INT_MAX : (int)(r % 101) - 50;
        }
        memcpy(b, a, n * sizeof *a);
        memcpy(want, a, n * sizeof *a);
        qsort(want, n, sizeof *want, compare);
        CHECK(alg_merge_sort(a, n) == ALG_OK);
        CHECK(alg_insertion_sort(b, n) == ALG_OK);
        CHECK(memcmp(a, want, n * sizeof *a) == 0);
        CHECK(memcmp(b, want, n * sizeof *a) == 0);
        for (int key = -55; key <= 55; key += 5) {
            size_t expected = 0;
            while (expected < n && want[expected] != key) ++expected;
            size_t l = SIZE_MAX, r = SIZE_MAX;
            alg_status ls = alg_linear_find(a, n, key, &l);
            alg_status rs = alg_binary_find(a, n, key, &r);
            if (expected == n) {
                CHECK(ls == ALG_NOT_FOUND && l == SIZE_MAX);
                CHECK(rs == ALG_NOT_FOUND && r == SIZE_MAX);
            } else {
                CHECK(ls == ALG_OK && l == expected);
                CHECK(rs == ALG_OK && r == expected);
            }
        }
    }
    for (uint64_t a1 = 1; a1 < 64; ++a1) {
        for (uint64_t b1 = 1; b1 < 64; ++b1) {
            uint64_t d = 0, result = 0;
            for (uint64_t i = 1; i <= a1 && i <= b1; ++i)
                if (a1 % i == 0 && b1 % i == 0) d = i;
            CHECK(alg_gcd(a1, b1) == d);
            CHECK(alg_lcm(a1, b1, &result) == ALG_OK && result == a1 * b1 / d);
        }
    }
}

int main(int argc, char **argv) {
    if (argc > 2) return EXIT_FAILURE;
    const char *mode = argc == 2 ? argv[1] : "all";
    bool all = strcmp(mode, "all") == 0;
    if (all || strcmp(mode, "functional") == 0) functional();
    if (all || strcmp(mode, "adversarial") == 0) adversarial();
    if (all || strcmp(mode, "differential") == 0) differential();
    if (!checks) return EXIT_FAILURE;
    printf("%s: %u comprobaciones exitosas\n", mode, checks);
    return EXIT_SUCCESS;
}

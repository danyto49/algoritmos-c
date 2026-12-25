#include "algoritmos.h"

#include <stdlib.h>
#include <string.h>

struct alg_stack {
    int *data;
    size_t size;
    size_t capacity;
};

const char *alg_status_text(alg_status status) {
    switch (status) {
        case ALG_OK: return "ok";
        case ALG_INVALID: return "argumento inválido";
        case ALG_NOT_FOUND: return "no encontrado";
        case ALG_EMPTY: return "pila vacía";
        case ALG_OVERFLOW: return "desbordamiento";
        case ALG_NO_MEMORY: return "memoria insuficiente";
        default: return "estado desconocido";
    }
}

static alg_status check_range(const int *a, size_t n) {
    if (n > SIZE_MAX / sizeof *a) return ALG_OVERFLOW;
    if (n && !a) return ALG_INVALID;
    return ALG_OK;
}

alg_status alg_linear_find(const int *a, size_t n, int key, size_t *index) {
    if (!index) return ALG_INVALID;
    alg_status status = check_range(a, n);
    if (status != ALG_OK) return status;
    for (size_t i = 0; i < n; ++i) {
        if (a[i] == key) {
            *index = i;
            return ALG_OK;
        }
    }
    return ALG_NOT_FOUND;
}

alg_status alg_binary_find(const int *a, size_t n, int key, size_t *index) {
    if (!index) return ALG_INVALID;
    alg_status status = check_range(a, n);
    if (status != ALG_OK) return status;
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] < key) lo = mid + 1;
        else hi = mid;
    }
    if (lo == n || a[lo] != key) return ALG_NOT_FOUND;
    *index = lo;
    return ALG_OK;
}

alg_status alg_insertion_sort(int *a, size_t n) {
    alg_status status = check_range(a, n);
    if (status != ALG_OK) return status;
    for (size_t i = 1; i < n; ++i) {
        int value = a[i];
        size_t j = i;
        while (j && a[j - 1] > value) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = value;
    }
    return ALG_OK;
}

/* Divide y vencerás; los índices representan intervalos semiabiertos. */
static void merge_range(int *a, int *tmp, size_t lo, size_t hi) {
    if (hi - lo < 2) return;
    size_t mid = lo + (hi - lo) / 2;
    merge_range(a, tmp, lo, mid);
    merge_range(a, tmp, mid, hi);
    size_t i = lo, j = mid, k = lo;
    while (i < mid && j < hi) {
        tmp[k++] = a[i] <= a[j] ? a[i++] : a[j++];
    }
    while (i < mid) tmp[k++] = a[i++];
    while (j < hi) tmp[k++] = a[j++];
    memcpy(a + lo, tmp + lo, (hi - lo) * sizeof *a);
}

alg_status alg_merge_sort(int *a, size_t n) {
    alg_status status = check_range(a, n);
    if (status != ALG_OK) return status;
    if (n < 2) return ALG_OK;
    int *tmp = malloc(n * sizeof *tmp);
    if (!tmp) return ALG_NO_MEMORY;
    merge_range(a, tmp, 0, n);
    free(tmp);
    return ALG_OK;
}

uint64_t alg_gcd(uint64_t a, uint64_t b) {
    while (b) {
        uint64_t r = a % b;
        a = b;
        b = r;
    }
    return a;
}

alg_status alg_lcm(uint64_t a, uint64_t b, uint64_t *out) {
    if (!out) return ALG_INVALID;
    if (!a || !b) {
        *out = 0;
        return ALG_OK;
    }
    uint64_t q = a / alg_gcd(a, b);
    if (q > UINT64_MAX / b) return ALG_OVERFLOW;
    *out = q * b;
    return ALG_OK;
}

alg_status alg_fibonacci(unsigned n, uint64_t *out) {
    if (!out) return ALG_INVALID;
    if (n > 93) return ALG_OVERFLOW; /* F(94) excede uint64_t */
    uint64_t a = 0, b = 1;
    if (n == 0) {
        *out = a;
        return ALG_OK;
    }
    for (unsigned i = 1; i < n; ++i) {
        uint64_t next = a + b;
        a = b;
        b = next;
    }
    *out = b;
    return ALG_OK;
}

bool alg_is_prime(uint32_t n) {
    if (n < 2) return false;
    if (n % 2 == 0) return n == 2;
    for (uint32_t d = 3; d <= n / d; d += 2) {
        if (n % d == 0) return false;
    }
    return true;
}

alg_status alg_stack_create(alg_stack **out) {
    if (!out) return ALG_INVALID;
    alg_stack *s = malloc(sizeof *s);
    if (!s) return ALG_NO_MEMORY;
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
    *out = s;
    return ALG_OK;
}

void alg_stack_destroy(alg_stack *s) {
    if (!s) return;
    free(s->data);
    free(s);
}

size_t alg_stack_size(const alg_stack *s) {
    return s ? s->size : 0;
}

alg_status alg_stack_push(alg_stack *s, int value) {
    if (!s) return ALG_INVALID;
    if (s->size == s->capacity) {
        const size_t max = SIZE_MAX / sizeof *s->data;
        if (s->capacity == max) return ALG_OVERFLOW;
        size_t capacity = s->capacity > max / 2 ? max :
                          s->capacity ? s->capacity * 2 : (max < 8 ? max : 8);
        int *data = realloc(s->data, capacity * sizeof *data);
        if (!data) return ALG_NO_MEMORY;
        s->data = data;
        s->capacity = capacity;
    }
    s->data[s->size++] = value;
    return ALG_OK;
}

alg_status alg_stack_pop(alg_stack *s, int *out) {
    if (!s || !out) return ALG_INVALID;
    if (!s->size) return ALG_EMPTY;
    *out = s->data[--s->size];
    return ALG_OK;
}

alg_status alg_stack_peek(const alg_stack *s, int *out) {
    if (!s || !out) return ALG_INVALID;
    if (!s->size) return ALG_EMPTY;
    *out = s->data[s->size - 1];
    return ALG_OK;
}

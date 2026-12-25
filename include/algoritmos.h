#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

typedef enum { ALG_OK = 0, ALG_INVALID, ALG_NOT_FOUND, ALG_EMPTY,
               ALG_OVERFLOW, ALG_NO_MEMORY } alg_status;

const char *alg_status_text(alg_status status);

/* Los rangos vacíos permiten NULL. Las salidas no cambian ante error.
 * La búsqueda binaria requiere valores ordenados ascendentemente. */
alg_status alg_linear_find(const int *a, size_t n, int key, size_t *index);
alg_status alg_binary_find(const int *a, size_t n, int key, size_t *index);
alg_status alg_insertion_sort(int *a, size_t n);
alg_status alg_merge_sort(int *a, size_t n);
uint64_t alg_gcd(uint64_t a, uint64_t b);
alg_status alg_lcm(uint64_t a, uint64_t b, uint64_t *out);
alg_status alg_fibonacci(unsigned n, uint64_t *out);
bool alg_is_prime(uint32_t n);

/* Pila dinámica opaca. Cada instancia pertenece al llamador.
 * No compartir simultáneamente entre hilos sin sincronización externa. */
typedef struct alg_stack alg_stack;
alg_status alg_stack_create(alg_stack **out);
void alg_stack_destroy(alg_stack *s);
size_t alg_stack_size(const alg_stack *s);
alg_status alg_stack_push(alg_stack *s, int value);
alg_status alg_stack_pop(alg_stack *s, int *out);
alg_status alg_stack_peek(const alg_stack *s, int *out);

#endif

#include "algoritmos.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int datos[] = {7, -2, 4, 4, 1};
    size_t n = sizeof datos / sizeof datos[0], pos;
    alg_status status = alg_merge_sort(datos, n);
    if (status != ALG_OK) {
        fprintf(stderr, "%s\n", alg_status_text(status));
        return EXIT_FAILURE;
    }
    printf("Orden ascendente:");
    for (size_t i = 0; i < n; ++i) printf(" %d", datos[i]);
    putchar('\n');
    if (alg_binary_find(datos, n, 4, &pos) == ALG_OK)
        printf("Primera aparición de 4: índice %zu\n", pos);
    uint64_t fib;
    if (alg_fibonacci(12, &fib) == ALG_OK)
        printf("F(12): %" PRIu64 "\n", fib);
    alg_stack *pila = NULL;
    int value;
    if (alg_stack_create(&pila) != ALG_OK) return EXIT_FAILURE;
    if (alg_stack_push(pila, 10) != ALG_OK ||
        alg_stack_push(pila, 20) != ALG_OK ||
        alg_stack_pop(pila, &value) != ALG_OK) {
        alg_stack_destroy(pila);
        return EXIT_FAILURE;
    }
    printf("POP: %d\n", value);
    alg_stack_destroy(pila);
    return EXIT_SUCCESS;
}

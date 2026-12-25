# Algoritmos C

Una biblioteca educativa y reutilizable de algoritmos en C17, con API pequeña,
ejemplos ejecutables y pruebas contra casos límite y oráculos independientes.

## Inicio rápido

Requiere compilador compatible con C17, `make` y `ar`. No necesita dependencias
externas. En Windows se puede ejecutar desde WSL o MSYS2 con GCC y GNU Make.

```bash
make
make demo
make test
make sanitize
```

Salida de ejemplo:

```text
Orden ascendente: -2 1 4 4 7
Primera aparición de 4: índice 2
F(12): 144
POP: 20
```

El archivo estático `build/libalgoritmos.a` se puede enlazar con cualquier
programa C17 que incluya `include/algoritmos.h`.

```bash
cc -std=c17 -Iinclude mi_programa.c build/libalgoritmos.a -o mi_programa
```

## API y complejidad

| Función | Resultado | Tiempo peor caso | Espacio adicional |
|---|---|---:|---:|
| `alg_linear_find` | Primer índice (inclusive sin ordenar) | O(n) | O(1) |
| `alg_binary_find` | Primer índice en arreglo ordenado | O(log n) | O(1) |
| `alg_insertion_sort` | Orden ascendente in situ | O(n²) | O(1) |
| `alg_merge_sort` | Orden ascendente estable | O(n log n) | O(n) |
| `alg_gcd` | Máximo común divisor (Euclides) | O(log min(a,b)) para positivos | O(1) |
| `alg_lcm` | Mínimo común múltiplo, con control de overflow | O(log min(a,b)) para positivos | O(1) |
| `alg_fibonacci` | F(n) para 0 ≤ n ≤ 93 | O(n), acotado | O(1) |
| `alg_is_prime` | Primalidad de entero de 32 bits sin signo | O(√n) | O(1) |
| `alg_stack_push` | Inserción LIFO | O(1) amortizado; O(n) al crecer | O(n) total |
| `alg_stack_peek/pop` | Cima (sin/con retirar) | O(1) | O(1) |

### Ejemplo breve

```c
#include "algoritmos.h"
#include <stdio.h>
int main(void) {
    int datos[] = {4, 2, 4, 1};
    size_t n = sizeof datos / sizeof datos[0], indice;
    if (alg_merge_sort(datos, n) != ALG_OK) return 1;
    if (alg_binary_find(datos, n, 4, &indice) == ALG_OK)
        printf("Primera ubicación: %zu\n", indice);
    return 0;
}
```

## Contrato de la biblioteca

* `ALG_OK`, `ALG_INVALID`, `ALG_NOT_FOUND`, `ALG_EMPTY`,
  `ALG_OVERFLOW`, `ALG_NO_MEMORY`: estados que se pueden traducir con
  `alg_status_text`. Los parámetros de salida permanecen intactos ante error.
* El llamador debe proporcionar arreglos válidos de al menos n elementos,
  además de salidas escribibles y no superpuestas con las entradas.
  Un arreglo vacío acepta `NULL`; uno no vacío no. No es posible verificar
  la vigencia de un puntero arbitrario en C.
* La búsqueda binaria presupone orden ascendente, no lo verifica para
  conservar la complejidad logarítmica.
* Las pilas son opacas y poseen su memoria; destruir una sola vez después
  de usarlas. `alg_stack_size(NULL)` devuelve 0 y destruir `NULL` es inocuo.
  No se garantiza seguridad multihilo.
* MCD(0,0)=0; MCM(a,0)=0; Fibonacci comienza F(0)=0, F(1)=1.
* La biblioteca no usa archivos, red, credenciales ni entrada global.

## Actividades para practicar

1. Rastrear búsqueda binaria con duplicados: por qué se conserva el primer índice.
2. Comparar las dos ordenaciones con una lista invertida y contar operaciones.
3. Implementar deshacer de una edición sencilla con la pila y representar el estado después de cada PUSH/POP.
4. Calcular períodos comunes usando MCD/MCM e identificar cuándo un resultado no cabe en 64 bits.

## Estructura

- `src/` e `include/`: implementación y API.
- `examples/`: ejemplo integral.
- `tests/`: pruebas funcionales, límites y comparaciones deterministas con oráculos.
- `.github/workflows/`: CI propuesto en Linux y macOS; consultar resultados reales una vez publicado.
- `docs/QA.md`: comprobaciones efectivamente ejecutadas y limitaciones.

Código original para fines educativos; sujeto a licencia MIT.

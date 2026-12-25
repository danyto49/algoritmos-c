# Control de calidad

Verificación local: GCC 14.2.0 en Linux, C17 con `-Wall -Wextra -Wpedantic
-Werror`. Las cifras son expresiones comprobadas (no miles de funciones
o archivos de prueba distintos).

| Pasada | Comando | Resultado |
|---|---|---|
| 1. Funcional | `make functional` | 19 comprobaciones exitosas |
| 2. Adversarial | `make adversarial` | 20.041 comprobaciones exitosas |
| 3. Regresión integral | `make test demo` | 57.998 comprobaciones exitosas y demo correcto |
| 3. Análisis instrumental | `ASAN_OPTIONS=detect_leaks=0 make sanitize` | 57.998 comprobaciones y demo correcto, sin errores ASan/UBSan |
| Adicional | GCC `-fanalyzer` | Compiló sin advertencias |

Las pasadas 1 y 2 están incluidas dentro de las 57.998 comprobaciones totales:
37.938 corresponden al ensayo diferencial. No sumamos ejecuciones repetidas.
Se comparan ambas ordenaciones con qsort en 600 arreglos reproducibles
(incluyen duplicados, valores negativos, INT_MIN e INT_MAX), y ambas
búsquedas con un recorrido de referencia, además de 3.969 pares MCD/MCM
contrastados por fuerza bruta.

Se probaron argumentos nulos, tamaños imposibles, preservación de resultados
ante error, extremos numéricos, 10.000 operaciones push y pop, capacidad
creciente y estado vacío. Se compiló la biblioteca estática y se ejecutó
un programa enlazado con ella.

El primer intento ASan/UBSan no completó porque LeakSanitizer no admite el
entorno bajo ptrace. Se desactivó exclusivamente LeakSanitizer para la
validación local y se repitieron las tres pasadas después de limpiar la
compilación. La opción por defecto del Makefile y de CI no lo deshabilita.
No se verificó detección de fugas con LeakSanitizer ni inyección de fallos de
asignación, tampoco ejecución en macOS o Windows. La matriz de GitHub Actions
está preparada, pero no acredita que haya corrido.

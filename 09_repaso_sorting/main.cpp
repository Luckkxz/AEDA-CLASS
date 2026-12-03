#include <iostream>
#include <array>
#include <vector>
#include <span>
#include <string>
#include <format>
#include <algorithm>
#include <utility>
#include <concepts>
#include "../01_Buildingblocks/helpers.h"

// ============================================================================
// SEMANA 12 / AEDA: ALGORITMOS DE ORDENAMIENTO (SORTING ALGORITHMS)
// REPASO INTEGRAL: PROPIEDADES, BUBBLE, MERGE (std::span), INTROSORT Y LINEALES
// ============================================================================

// ============================================================================
// LECCION 43: Fundamentos, Propiedades y Cota Inferior por Comparaciones
// ============================================================================
void leccion_43_fundamentos_y_propiedades() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 43: Propiedades y Cota Inferior de Sorting" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * CRITERIOS FORMALES PARA EVALUAR UN ALGORITMO DE ORDENAMIENTO:
     *
     * 1. ESTABILIDAD (Stability):
     *    Un algoritmo es ESTABLE si dos elementos con la MISMA clave conservan
     *    su orden relativo original despues de ordenar.
     *    Ejemplo:
     *      Entrada:  [(2, "Ana"), (1, "Luis"), (2, "Beto")]
     *      Estable:  [(1, "Luis"), (2, "Ana"), (2, "Beto")]   <-- Ana sigue antes que Beto
     *      Inestable:[(1, "Luis"), (2, "Beto"), (2, "Ana")]   <-- Se invirtieron
     *    ¿Por que importa en la vida real / examen?
     *    Para ordenar por multiples criterios (ej: primero por nombre, luego
     *    ordenamiento estable por nota -> empates quedan ordenados por nombre).
     *
     * 2. IN-PLACE (En el sitio):
     *    Solo usa O(1) o O(log n) de memoria auxiliar extra (sin contar la entrada).
     *    - Bubble, Insertion, Selection, HeapSort -> O(1) espacio auxiliar.
     *    - QuickSort -> O(log n) promedio por stack de recursion (O(n) peor caso).
     *    - MergeSort (arrays) -> NO es in-place, requiere arreglo auxiliar O(n).
     *
     * 3. ADAPTABILIDAD:
     *    Aprovecha cuando la entrada ya esta parcial o totalmente ordenada
     *    para reducir su tiempo (ej: Insertion Sort o Bubble Sort con flag `swapped`
     *    bajan a O(n) en arreglo ordenado).
     *
     * 4. COTA INFERIOR TEORICA (¡PREGUNTA FIJA DE EXAMEN!):
     *    Cualquier algoritmo basado UNICAMENTE en comparaciones binarias (<, <=, >)
     *    tiene una cota inferior de:
     *               Omega(n log n) en el peor caso y caso promedio.
     *    Demostracion breve: Existen n! permutaciones posibles; un arbol binario
     *    de decision con n! hojas tiene altura h >= log2(n!) = Omega(n log n).
     */

    std::cout << "Resumen de Propiedades:" << std::endl;
    std::cout << "  - Estabilidad: Preserva orden relativo de claves iguales." << std::endl;
    std::cout << "  - In-Place:    Memoria extra O(1) o O(log n)." << std::endl;
    std::cout << "  - Cota baja:   Todo sort por comparaciones requiere Omega(n log n) peor caso." << std::endl;
}

// ============================================================================
// LECCION 44: Algoritmos Elementales O(n^2): Bubble, Insertion y Selection
// ============================================================================
template <std::totally_ordered T, std::size_t N>
static void bubbleSortConTraza(std::array<T, N>& arr) {
    int pasadas = 0;
    int swaps = 0;
    for (std::size_t i{0}; i < N; ++i) {
        bool swapped{false};
        pasadas++;
        // Nota de clase: N - 1 - i omite el sufijo ya ordenado al final
        for (std::size_t j{0}; j < N - 1 - i; ++j) {
            // ¡TRAMPA DE ESTABILIDAD!
            // Si pusieramos `>=` en lugar de `>`, intercambiariamos elementos iguales
            // y Bubble Sort dejaria de ser ESTABLE.
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
                swaps++;
            }
        }
        if (!swapped) break; // Corte temprano -> Mejor caso O(n)
    }
    std::cout << std::format("  Pasadas ejecutadas: {} | Swaps totales: {}", pasadas, swaps) << std::endl;
}

void leccion_44_algoritmos_cuadraticos() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 44: Algoritmos O(n^2) y Trampas Clasicas" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * COMPARACION INTERNA DE LOS 3 ELEMENTALES:
     *
     * 1. BUBBLE SORT (con flag `swapped`):
     *    - Mecanica: Empuja el maximo restante al final en cada pasada.
     *    - Peor caso (orden inverso): O(n^2), realiza n(n-1)/2 comparaciones y swaps.
     *    - Mejor caso (ya ordenado): O(n) gracias a `if (!swapped) break;` (1 pasada).
     *    - Estable: SI (con `>` estricto).
     *
     * 2. INSERTION SORT:
     *    - Mecanica: Inserta cada elemento en su posicion correcta dentro del prefijo ordenado.
     *    - Peor caso: O(n^2). Mejor caso: O(n).
     *    - Estable: SI.
     *    - DATO CLAVE: Es el MAS RAPIDO en la practica para arreglos muy pequenos
     *      (N <= 16 o 32) por localidad de cache; por eso `std::sort` (Introsort)
     *      lo usa al final de la recursion!
     *
     * 3. SELECTION SORT:
     *    - Mecanica: Busca el minimo en [i, n) y hace UN solo swap con arr[i].
     *    - Peor, promedio Y MEJOR caso: SIEMPRE Theta(n^2) comparaciones (NO adaptable).
     *    - Ventaja unica: Minimiza escrituras en memoria (a lo sumo n-1 swaps).
     *    - Estable: NO (en su forma clasica con swaps a larga distancia).
     *      Contraejemplo: [2a, 2b, 1] -> swap(2a, 1) -> [1, 2b, 2a] (se invirtieron!).
     */

    std::array<int, 8> desordenado{1, 3, 8, 2, 9, 2, 5, 6};
    std::array<int, 8> ordenado{1, 2, 2, 3, 5, 6, 8, 9};

    std::cout << "Bubble Sort en arreglo desordenado {1,3,8,2,9,2,5,6}:" << std::endl;
    bubbleSortConTraza(desordenado);

    std::cout << "Bubble Sort en arreglo YA ordenado {1,2,2,3,5,6,8,9}:" << std::endl;
    bubbleSortConTraza(ordenado);
    std::cout << "  -> Solo 1 pasada (O(n)) gracias al flag `swapped`!" << std::endl;
}

// ============================================================================
// LECCION 45: Merge Sort con std::span y Rango Semiabierto [a, b)
// (IMPLEMENTACION EXACTA DEL PROFESOR - CONCEPTS C++20)
// ============================================================================
template <std::totally_ordered T>
static constexpr void ownMergeRepaso(std::span<T> arr, std::span<T> aux,
                                     std::size_t a, std::size_t m, std::size_t b) noexcept {
    std::size_t i{a}; // Lectura en mitad izquierda [a, m)
    std::size_t j{m}; // Lectura en mitad derecha [m, b)
    std::size_t k{a}; // Escritura en auxiliar [a, b)

    while (i < m && j < b) {
        // ¡CLAVE DE ESTABILIDAD!: <= prioriza el elemento de la izquierda en empates.
        if (arr[i] <= arr[j]) {
            aux[k++] = std::move(arr[i++]);
        } else {
            aux[k++] = std::move(arr[j++]);
        }
    }
    while (i < m) aux[k++] = std::move(arr[i++]);
    while (j < b) aux[k++] = std::move(arr[j++]);

    for (std::size_t idx{a}; idx < b; ++idx) {
        arr[idx] = std::move(aux[idx]);
    }
}

template <std::totally_ordered T>
static constexpr void mergeSortRecRepaso(std::span<T> arr, std::span<T> aux,
                                         std::size_t a, std::size_t b) noexcept {
    // Caso base: rango vacio (b == a) o de 1 elemento (b - a == 1)
    if (b - a <= 1) return;

    // Evita overflow frente a (a + b) / 2 cuando a y b son grandes:
    const std::size_t m = a + (b - a) / 2;

    mergeSortRecRepaso(arr, aux, a, m);
    mergeSortRecRepaso(arr, aux, m, b);
    ownMergeRepaso(arr, aux, a, m, b);
}

void leccion_45_merge_sort_y_span() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 45: Merge Sort, Divide y Venceras y std::span" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * ANALISIS DE MERGE SORT (PPT + CODIGO DE CLASE):
     *
     * 1. Recurrencia por Teorema Maestro:
     *      T(n) = 2 * T(n/2) + Theta(n)
     *      Caso 2 del Teorema Maestro -> T(n) = Theta(n log n)
     *    GARANTIA: Su mejor, promedio y peor caso son IDENTICOS: O(n log n).
     *
     * 2. ¿Por que el profesor prealoca UN solo arreglo `aux` al inicio?
     *    Si cada llamada recursiva creara un `std::vector` temporal, hariamos
     *    O(n) asignaciones dinamicas en el heap (muy lento). Prealocar un
     *    unico `aux` de tamano N reduce el overhead manteniendo espacio O(n).
     *
     * 3. ¿Que aporta C++20 `std::span<T>` y `std::totally_ordered`?
     *    - `std::span<T>` es una vista no-propietaria (puntero + longitud):
     *      funciona sobre `std::array`, `std::vector` o arreglos C sin copiar datos.
     *    - `std::totally_ordered<T>` valida en tiempo de compilacion que T
     *      soporte todos los operadores de comparacion (<, <=, >, >=, ==, !=).
     *
     * 4. Convencion semiabierta [a, b):
     *    - Tamano del subarreglo = b - a.
     *    - Mitad izquierda: [a, m), Mitad derecha: [m, b).
     *    - Permite partir sin off-by-one errors y calcular `m = a + (b - a) / 2`.
     */

    std::array<int, 8> datos{1, 3, 8, 2, 9, 2, 5, 6};
    std::array<int, 8> aux{};

    std::cout << "Antes de MergeSort:   ";
    for (int x : datos) std::cout << x << " ";
    std::cout << std::endl;

    mergeSortRecRepaso(std::span<int>{datos}, std::span<int>{aux}, 0, datos.size());

    std::cout << "Despues de MergeSort: ";
    for (int x : datos) std::cout << x << " ";
    std::cout << std::endl;
}

// ============================================================================
// LECCION 46: QuickSort, Introsort (std::sort) y Strict Weak Ordering
// ============================================================================
void leccion_46_quicksort_introsort_y_stl() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 46: QuickSort, Introsort y Comparadores STL" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * QUICKSORT vs INTROSORT (std::sort):
     *
     * 1. QuickSort Clasico:
     *    - Promedio: O(n log n), muy rapido por localidad de cache y ser in-place.
     *    - Peor caso: O(n^2) si el pivote siempre es el minimo o maximo
     *      (ej: arreglo ya ordenado eligiendo siempre el primer/ultimo elemento).
     *    - Estable: NO.
     *
     * 2. ¿Que usa `std::sort` en la STL de C++? (¡FIJA DE EXAMEN!):
     *    No usa QuickSort puro, sino INTROSORT (Introspective Sort):
     *    - Empieza con QuickSort.
     *    - Si la profundidad de recursion excede 2 * floor(log2(n)), cambia a
     *      HEAPSORT para garantizar O(n log n) en el peor caso!
     *    - Cuando los subarreglos son pequenos (<= 16), aplica INSERTION SORT.
     *    - NO es estable. (Para estabilidad usar `std::stable_sort`, que usa MergeSort).
     *
     * 3. ¡TRAMPA MORTAL DE EXAMEN!: Strict Weak Ordering (Orden Debil Estricto)
     *    El comparador pasado a `std::sort` debe cumplir:
     *    - Irreflexividad: comp(a, a) == false.
     *    - Asimetria: si comp(a, b) es true, comp(b, a) debe ser false.
     *    - Transitividad: si comp(a, b) y comp(b, c), entonces comp(a, c).
     *
     *    ERROR COMUN EN C++:
     *    `std::sort(v.begin(), v.end(), [](int a, int b) { return a <= b; });`
     *    Usar `<=` en vez de `<` VIOLA la irreflexividad (`comp(5, 5)` da true)
     *    y provoca COMPORTAMIENTO INDEFINIDO (Segmentation Fault / loop infinito).
     */

    struct Alumno {
        std::string nombre;
        int nota;
    };

    std::vector<Alumno> aula{
        {"Carlos", 15}, {"Ana", 18}, {"Luis", 15}, {"Beto", 18}
    };

    // std::stable_sort preserva el orden relativo original en empates:
    // Ana (18) quedara antes que Beto (18), y Carlos (15) antes que Luis (15).
    std::stable_sort(aula.begin(), aula.end(), [](const Alumno& a, const Alumno& b) {
        return a.nota > b.nota; // Orden descendente por nota (estricto `>`)
    });

    std::cout << "Resultado de std::stable_sort por nota descendente:" << std::endl;
    for (const auto& al : aula) {
        std::cout << std::format("  {:6s} -> Nota: {}", al.nombre, al.nota) << std::endl;
    }

    // ESQUEMA DE LOMUTO EN RANGO SEMIABIERTO [a, b) (PPT DIAPOSITIVA 5):
    // pivot = arr[b - 1], frontera i = a, barrido j de a hasta b - 2.
    // Si arr[j] <= pivot -> swap(arr[i], arr[j]), i++. Al final swap(arr[i], arr[b - 1]).
    // Nota de Localidad de Cache (PPT Diapositiva 6):
    //   - Bubble Sort: Alta (acceso secuencial contiguo).
    //   - Merge Sort:  Media (copia constantemente entre arr y aux).
    //   - Quick Sort:  Muy Alta (opera in-place sobre segmentos contiguos en L1/L2).
    auto lomutoQuickSort = [](auto& self, std::span<int> arr, std::size_t a, std::size_t b) -> void {
        if (b - a <= 1) return;
        int pivot = arr[b - 1];
        std::size_t i = a;
        for (std::size_t j = a; j < b - 1; ++j) {
            if (arr[j] <= pivot) {
                std::swap(arr[i], arr[j]);
                ++i;
            }
        }
        std::swap(arr[i], arr[b - 1]);
        self(self, arr, a, i);
        self(self, arr, i + 1, b);
    };
    std::vector<int> qv{8, 3, 1, 7, 0, 10, 2};
    lomutoQuickSort(lomutoQuickSort, qv, 0, qv.size());
    std::cout << "QuickSort (Lomuto [a, b)) sobre {8,3,1,7,0,10,2}: ";
    for (int x : qv) std::cout << x << " ";
    std::cout << std::endl;
}

// ============================================================================
// LECCION 47: Ordenamiento Lineal sin Comparaciones: Counting y Radix Sort
// ============================================================================
void leccion_47_ordenamiento_lineal() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 47: Counting Sort y Radix Sort O(n + k)" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * ¿COMO ROMPEN LA BARRERA DE Omega(n log n)?
     * No comparan elementos entre si! Usan propiedades numericas/posicionales
     * (indices de arreglo o digitos).
     *
     * 1. COUNTING SORT:
     *    - Requisito: Claves enteras en un rango acotado [0, k].
     *    - Complejidad: Tiempo O(n + k), Espacio O(n + k).
     *    - Si k = O(n), es O(n) lineal!
     *    - Si k = 10^9 y n = 100 -> IMPRACTICABLE en memoria y tiempo.
     *    - Es ESTABLE si se reconstruye recorriendo el arreglo original de derecha a izquierda.
     *
     * 2. RADIX SORT:
     *    - Ordena digito por digito (de menos significativo LSD a mas significativo MSD)
     *      usando un algoritmo ESTABLE en cada pasada (normalmente Counting Sort).
     *    - Complejidad: O(d * (n + b)), donde d = cantidad de digitos y b = base (ej. 10 o 256).
     *    - ¡PREGUNTA DE EXAMEN!: ¿Que pasa si la subrutina de cada digito en
     *      Radix Sort NO fuera estable?
     *      RESPUESTA: El algoritmo FALLA y destruye el orden logrado por los digitos previos!
     */

    std::vector<int> vals{4, 2, 2, 8, 3, 3, 1};
    int max_val = *std::max_element(vals.begin(), vals.end());

    std::vector<int> count(max_val + 1, 0);
    for (int x : vals) count[x]++;

    // Suma de prefijos para posiciones estables
    for (std::size_t i = 1; i < count.size(); ++i) count[i] += count[i - 1];

    std::vector<int> salida(vals.size());
    // Recorrido inverso garantiza estabilidad!
    for (int i = static_cast<int>(vals.size()) - 1; i >= 0; --i) {
        int val = vals[i];
        salida[count[val] - 1] = val;
        count[val]--;
    }

    std::cout << "Counting Sort estable sobre {4, 2, 2, 8, 3, 3, 1}: ";
    for (int x : salida) std::cout << x << " ";
    std::cout << std::endl;
}

// ============================================================================
// LECCION 48: Gran Matriz Comparativa de Sorting (EXAMEN FINAL)
// ============================================================================
void leccion_48_matriz_comparativa_sorting() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 48: Matriz Comparativa de Sorting (Final)" << std::endl;
    std::cout << "==================================================" << std::endl;

    std::cout << R"(
+----------------+--------------+--------------+--------------+-----------+----------+-----------+
| ALGORITMO      | MEJOR CASO   | PROMEDIO     | PEOR CASO    | ESPACIO   | ESTABLE? | IN-PLACE? |
+----------------+--------------+--------------+--------------+-----------+----------+-----------+
| Bubble Sort*   | O(n)         | O(n^2)       | O(n^2)       | O(1)      | SI       | SI        |
| Insertion Sort | O(n)         | O(n^2)       | O(n^2)       | O(1)      | SI       | SI        |
| Selection Sort | O(n^2)       | O(n^2)       | O(n^2)       | O(1)      | NO       | SI        |
| Merge Sort     | O(n log n)   | O(n log n)   | O(n log n)   | O(n)      | SI       | NO        |
| Quick Sort     | O(n log n)   | O(n log n)   | O(n^2)       | O(log n)  | NO       | SI        |
| Heap Sort      | O(n log n)   | O(n log n)   | O(n log n)   | O(1)      | NO       | SI        |
| std::sort      | O(n log n)   | O(n log n)   | O(n log n)   | O(log n)  | NO       | SI        |
| std::stable_s. | O(n log n)   | O(n log n)   | O(n log n)   | O(n)      | SI       | NO        |
| Counting Sort  | O(n + k)     | O(n + k)     | O(n + k)     | O(n + k)  | SI       | NO        |
+----------------+--------------+--------------+--------------+-----------+----------+-----------+
* Bubble Sort logra O(n) en mejor caso solo con bandera de parada temprana (`swapped`).
)" << std::endl;

    std::cout << "PREGUNTAS FIJAS DE EXAMEN FINAL:" << std::endl;
    std::cout << "1. ¿Por que std::sort no acepta std::list::iterator?" << std::endl;
    std::cout << "   -> Porque requiere Random Access Iterators (it + k), y std::list solo tiene Bidirectional." << std::endl;
    std::cout << "      (En std::list se usa su metodo miembro `lista.sort()`, que implementa Merge Sort)." << std::endl;
    std::cout << "2. ¿Que pasa si el comparador de std::sort retorna `a <= b`?" << std::endl;
    std::cout << "   -> Viola Strict Weak Ordering (irreflexividad) y causa Undefined Behavior / crash." << std::endl;
    std::cout << "3. ¿Cual algoritmo garantiza O(n log n) en el peor caso Y es estable?" << std::endl;
    std::cout << "   -> Merge Sort (y en la STL, std::stable_sort)." << std::endl;
}

int main() {
    std::cout << "===========================================================" << std::endl;
    std::cout << "     REPASO AEDA - SEMANA 12: ALGORITMOS DE ORDENAMIENTO   " << std::endl;
    std::cout << "===========================================================" << std::endl;

    leccion_43_fundamentos_y_propiedades();
    leccion_44_algoritmos_cuadraticos();
    leccion_45_merge_sort_y_span();
    leccion_46_quicksort_introsort_y_stl();
    leccion_47_ordenamiento_lineal();
    leccion_48_matriz_comparativa_sorting();

    return 0;
}

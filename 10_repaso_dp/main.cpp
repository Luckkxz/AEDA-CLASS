#include <iostream>
#include <vector>
#include <span>
#include <limits>
#include <algorithm>
#include <format>
#include <string>
#include <utility>
#include "../01_Buildingblocks/helpers.h"

// ============================================================================
// SEMANA 13 / AEDA: PROGRAMACION DINAMICA (DYNAMIC PROGRAMMING)
// REPASO INTEGRAL: COIN CHANGE, TOP-DOWN, BOTTOM-UP, RECONSTRUCCION, LIS, 0/1 KNAPSACK
// ============================================================================

// ¡PREGUNTA DE EXAMEN!: ¿Por que dividir max() entre 2?
// Si usaramos INT_MAX directamente, al hacer `solve(x - c) + 1` se produciria
// INTEGER OVERFLOW (Signed Overflow = Undefined Behavior -> numero negativo).
constexpr int INF = std::numeric_limits<int>::max() / 2;

// ============================================================================
// LECCION 49: ¿Por que Greedy falla? Los 2 Pilares de Programacion Dinamica
// ============================================================================
void leccion_49_greedy_vs_dp_y_pilares() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 49: ¿Cuando falla Greedy y nace la DP?" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * EL PROBLEMA DEL CAMBIO DE MONEDAS (COIN CHANGE - CASO DEL PROFESOR):
     * Monedas disponibles: C = {1, 3, 4}
     * Objetivo: formar x = 6 (o x = 10) con el MINIMO numero de monedas.
     *
     * ¿Que hace el algoritmo VORAZ (Greedy - tomar siempre la moneda mas grande)?
     *   Para x = 6:
     *     Toma 4 -> queda 2 -> toma 1 -> toma 1  ===> {4, 1, 1} = 3 MONEDAS (SUBOPTIMO!)
     *   Solucion OPTIMA real (DP):
     *     {3, 3} = 2 MONEDAS!
     *
     * LOS 2 REQUISITOS FORMALES PARA APLICAR PROGRAMACION DINAMICA (¡FIJA DE EXAMEN!):
     * 1. SUBESTRUCTURA OPTIMA (Optimal Substructure):
     *    La solucion optima de un problema de tamano `x` se puede construir a partir
     *    de soluciones optimas de subproblemas mas pequenos:
     *       solve(x) = min_{c in C} ( solve(x - c) + 1 )
     *
     * 2. SUBPROBLEMAS SUPERPUESTOS (Overlapping Subproblems):
     *    El arbol de recursion vuelve a calcular exactamente los mismos estados
     *    muchas veces (ej. solve(3) se calcula decenas de veces en la recursion ingenua).
     *    (Si los subproblemas NO se superpusieran, seria Divide y Venceras como MergeSort).
     */

    const std::vector<int> coins{1, 3, 4};
    int target = 6;

    // Simulacion Greedy (orden descendente):
    int rem = target, greedy_cnt = 0;
    std::cout << "Greedy para x = 6 con monedas {1, 3, 4}: ";
    for (int i = static_cast<int>(coins.size()) - 1; i >= 0; --i) {
        while (rem >= coins[i]) {
            rem -= coins[i];
            greedy_cnt++;
            std::cout << coins[i] << " ";
        }
    }
    std::cout << std::format("-> Total = {} monedas (FALLA, optimo es 2: 3 + 3)", greedy_cnt) << std::endl;
}

// ============================================================================
// LECCION 50: Recursion Ingenua O(k^n) vs Top-Down con Memoizacion O(k*n)
// ============================================================================
static int solveNaiveCount(int x, std::span<const int> coins, int& calls) {
    calls++;
    if (x < 0) return INF;
    if (x == 0) return 0;
    int best = INF;
    for (int c : coins) {
        best = std::min(best, solveNaiveCount(x - c, coins, calls) + 1);
    }
    return best;
}

static int solveMemoCount(int x, std::span<const int> coins,
                          std::vector<bool>& ready, std::vector<int>& value, int& calls) {
    calls++;
    if (x < 0) return INF;   // Validar ANTES de indexar `ready[x]` (evita out-of-bounds)
    if (x == 0) return 0;
    if (ready[x]) return value[x]; // ¡Poda exponencial! Reutiliza en O(1)

    int best = INF;
    for (int c : coins) {
        best = std::min(best, solveMemoCount(x - c, coins, ready, value, calls) + 1);
    }
    ready[x] = true;
    value[x] = best;
    return best;
}

void leccion_50_naive_vs_memoizacion() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 50: Recursion Ingenua vs Memoizacion (Top-Down)" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * ARBOL DE RECURSION INGENUA vs MEMOIZACION:
     *
     *                 solve(6)
     *          /         |         \
     *      solve(5)   solve(3)   solve(2)
     *      /  |  \     / | \      ...
     *   s(4) s(2) s(1) ...    <-- ¡solve(2), solve(3), solve(1) se repiten cientos de veces!
     *
     * COMPLEJIDAD (para objetivo n y k tipos de monedas):
     * - Recursion Ingenua: Tiempo O(k^n) EXPONENCIAL -> Colapsa incluso para n = 35.
     * - Top-Down (Memoizacion):
     *     Cada estado x in [0, n] se calcula UNA SOLA VEZ y hace k iteraciones.
     *     Tiempo:  O(k * n) POLINOMIAL.
     *     Espacio: O(n) para tablas `ready` y `value` + O(n) en el Call Stack recursivo.
     *
     * ¡TRAMPA DE MEMOIZACION!:
     * ¿Por que usar `ready[x]` aparte de `value[x]` (o inicializar con -1)?
     * Porque un subproblema puede ser inalcanzable (su resultado es INF). Si solo
     * preguntaras `if (value[x] != INF)`, recalcularías estados imposibles una y otra vez!
     */

    const std::vector<int> coins{1, 3, 4};
    int target = 15; // Mismo target del codigo de clase!

    int calls_naive = 0;
    int ans_naive = solveNaiveCount(target, coins, calls_naive);

    int calls_memo = 0;
    std::vector<bool> ready(target + 1, false);
    std::vector<int> value(target + 1, INF);
    int ans_memo = solveMemoCount(target, coins, ready, value, calls_memo);

    std::cout << std::format("Target = {} | Monedas = {{1, 3, 4}}:", target) << std::endl;
    std::cout << std::format("  - Recursion Ingenua:  resultado = {} | llamadas = {}", ans_naive, calls_naive) << std::endl;
    std::cout << std::format("  - Top-Down Memoizado: resultado = {} | llamadas = {}", ans_memo, calls_memo) << std::endl;
}

// ============================================================================
// LECCION 51: Bottom-Up (Tabulacion) y Reconstruccion con DPResult
// ============================================================================
struct DPResultRepaso {
    std::vector<int> table;  // table[x] = min monedas para x
    std::vector<int> choice; // choice[x] = primera moneda elegida para x
};

static DPResultRepaso solveBottomUpRepaso(int n, std::span<const int> coins) {
    std::vector<int> value(n + 1, INF);
    std::vector<int> first(n + 1, -1);
    value[0] = 0; // Caso base: 0 monedas para formar 0

    for (int x = 1; x <= n; ++x) {
        for (const int c : coins) {
            if (x - c >= 0 && value[x - c] + 1 < value[x]) {
                value[x] = value[x - c] + 1;
                first[x] = c;
            }
        }
    }
    return {std::move(value), std::move(first)};
}

void leccion_51_bottom_up_y_reconstruccion() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 51: Bottom-Up (Tabulacion) y Reconstruccion" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * TOP-DOWN vs BOTTOM-UP:
     * - Bottom-Up resuelve iterativamente desde x = 0 hasta x = n en orden topologico.
     * - VENTAJA EN C++: Cero riesgo de Stack Overflow cuando n = 10^6 (Top-Down
     *   recursivo revienta el stack del sistema operativo ~8 MB).
     * - Reconstruccion de solucion (Backtracking sobre tabla `first`):
     *   Empezamos en curr = n; mientras curr > 0, tomamos `coin = first[curr]`
     *   y hacemos `curr -= coin`.
     */

    const std::vector<int> coins{1, 3, 4};
    int target = 15;
    auto res = solveBottomUpRepaso(target, coins);

    std::cout << "Tabla value[0..15]: ";
    for (int v : res.table) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << std::format("Reconstruccion optima para {} ({} monedas): ", target, res.table[target]);
    int curr = target;
    while (curr > 0) {
        int c = res.choice[curr];
        std::cout << c << (curr - c > 0 ? " + " : "");
        curr -= c;
    }
    std::cout << " = " << target << std::endl;
}

// ============================================================================
// LECCION 52: Conteo de Formas (Orden de Bucles) y LIS
// ============================================================================
void leccion_52_conteo_de_formas_y_lis() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 52: Conteo de Formas y Subsecuencia Creciente (LIS)" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * 1. TRAMPA CLASICA DE CONTEO DE MONEDAS (PERMUTACIONES vs COMBINACIONES):
     *    Queremos contar de cuantas formas podemos sumar `target` con `coins`.
     *
     *    A) Si el orden IMPORTA (ej: 1+3 y 3+1 cuentan como 2 formas -> Permutaciones):
     *       Bucle externo: `x` de 1 a target.
     *       Bucle interno: `c` en coins.
     *       dp[x] += dp[x - c]
     *
     *    B) Si el orden NO importa (ej: {1, 3} es la misma combinacion -> Combinaciones):
     *       Bucle externo: `c` en coins.
     *       Bucle interno: `x` de c a target.
     *       dp[x] += dp[x - c]
     *
     * 2. LONGEST INCREASING SUBSEQUENCE (LIS):
     *    Dado un arreglo A[0..n-1], hallar la longitud de la subsecuencia estrictamente
     *    creciente mas larga (no necesariamente contigua).
     *    - Enfoque DP O(n^2): dp[i] = 1 + max(dp[j]) para todo j < i con A[j] < A[i].
     *    - Enfoque optimizado con std::lower_bound: O(n log n).
     */

    const std::vector<int> coins{1, 3, 4};
    int target = 5;

    // A) Permutaciones (orden importa)
    std::vector<int> perm(target + 1, 0);
    perm[0] = 1;
    for (int x = 1; x <= target; ++x) {
        for (int c : coins) {
            if (x - c >= 0) perm[x] += perm[x - c];
        }
    }

    // B) Combinaciones (orden no importa)
    std::vector<int> comb(target + 1, 0);
    comb[0] = 1;
    for (int c : coins) {
        for (int x = c; x <= target; ++x) {
            comb[x] += comb[x - c];
        }
    }

    std::cout << std::format("Formas de sumar {} con {{1, 3, 4}}:", target) << std::endl;
    std::cout << std::format("  - Permutaciones (bucle externo x): {} formas", perm[target]) << std::endl;
    std::cout << std::format("  - Combinaciones (bucle externo c): {} formas", comb[target]) << std::endl;

    // LIS en O(n^2)
    std::vector<int> seq{6, 2, 5, 1, 7, 4, 8, 3};
    std::vector<int> lis(seq.size(), 1);
    for (std::size_t i = 0; i < seq.size(); ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            if (seq[j] < seq[i]) {
                lis[i] = std::max(lis[i], lis[j] + 1);
            }
        }
    }
    int max_lis = *std::max_element(lis.begin(), lis.end());
    std::cout << std::format("LIS de {{6, 2, 5, 1, 7, 4, 8, 3}}: longitud = {} (ej: 2, 5, 7, 8)", max_lis) << std::endl;
}

// ============================================================================
// LECCION 53: DP Bidimensional: Mochila 0/1 (0/1 Knapsack) y Grillas
// ============================================================================
void leccion_53_dp_2d_knapsack() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 53: DP 2D - Mochila 0/1 (0/1 Knapsack)" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * MOCHILA 0/1 (CADA OBJETO SE TOMA 0 O 1 VEZ):
     * - N objetos, cada uno con peso `w[i]` y valor `v[i]`. Capacidad maxima `W`.
     * - Estado 2D: dp[i][cap] = maximo valor usando primeros `i` objetos con capacidad `cap`.
     *   Transicion:
     *     dp[i][cap] = dp[i-1][cap]   (no tomar objeto i)
     *     si cap >= w[i]: max(..., v[i] + dp[i-1][cap - w[i]])  (tomar objeto i)
     * - Complejidad: Tiempo O(N * W), Espacio O(N * W).
     *
     * ¡TRAMPA DE OPTIMIZACION A 1D (O(W) espacio)!:
     * En Mochila 0/1, el bucle de capacidad `cap` DEBE ir en orden INVERSO (W -> w[i]).
     * Si fuera en orden creciente (w[i] -> W), estariamos permitiendo tomar el MISMO
     * objeto varias veces (Mochila Ilimitada / Unbounded Knapsack).
     */

    int W = 7;
    std::vector<int> peso{1, 3, 4, 5};
    std::vector<int> valor{1, 4, 5, 7};

    std::vector<int> dp(W + 1, 0);
    for (std::size_t i = 0; i < peso.size(); ++i) {
        // Recorrido INVERSO obligatorio para 0/1 Knapsack!
        for (int cap = W; cap >= peso[i]; --cap) {
            dp[cap] = std::max(dp[cap], dp[cap - peso[i]] + valor[i]);
        }
    }

    std::cout << std::format("Mochila 0/1 con capacidad W = {}: valor maximo = {}", W, dp[W]) << std::endl;
}

// ============================================================================
// LECCION 54: Matriz Comparativa de Paradigmas y Preguntas de Examen Final
// ============================================================================
void leccion_54_matriz_comparativa_dp() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 54: Matriz Comparativa de Enfoques DP" << std::endl;
    std::cout << "==================================================" << std::endl;

    std::cout << R"(
+---------------------+------------------+------------------+---------------------+----------------------+
| ENFOQUE             | TIEMPO (Monedas) | ESPACIO          | RIESGO STACK OVF?   | OBSERVACION CLAVE    |
+---------------------+------------------+------------------+---------------------+----------------------+
| Greedy (Voraz)      | O(k log k + n)   | O(1)             | NO                  | NO siempre es optimo |
| Recursion Ingenua   | O(k^n)           | O(n) (call stack)| SI                  | Recalcula estados    |
| DP Top-Down (Memo)  | O(k * n)         | O(n) + O(n) stack| SI (si n > 10^5)    | Solo calcula utiles  |
| DP Bottom-Up (Tab.) | O(k * n)         | O(n)             | NO (iterativo)      | Mas rapido en C++    |
+---------------------+------------------+------------------+---------------------+----------------------+
)" << std::endl;

    std::cout << "PREGUNTAS FIJAS DE EXAMEN FINAL:" << std::endl;
    std::cout << "1. ¿Por que en Coin Change el profesor define `INF = numeric_limits<int>::max() / 2`?" << std::endl;
    std::cout << "   -> Para evitar Signed Integer Overflow (Undefined Behavior) al sumar `+ 1` a estados inalcanzables." << std::endl;
    std::cout << "2. ¿Que diferencia hay entre Divide y Venceras (MergeSort) y Programacion Dinamica?" << std::endl;
    std::cout << "   -> En Divide y Venceras los subproblemas son DISJUNTOS; en DP los subproblemas se SUPERPONEN." << std::endl;
    std::cout << "3. En Mochila 0/1 optimizada a un arreglo 1D, ¿por que `cap` se recorre de W hacia atras?" << std::endl;
    std::cout << "   -> Para no reutilizar el mismo objeto multiples veces en la misma iteracion." << std::endl;
}

int main() {
    std::cout << "===========================================================" << std::endl;
    std::cout << "    REPASO AEDA - SEMANA 13: PROGRAMACION DINAMICA (DP)    " << std::endl;
    std::cout << "===========================================================" << std::endl;

    leccion_49_greedy_vs_dp_y_pilares();
    leccion_50_naive_vs_memoizacion();
    leccion_51_bottom_up_y_reconstruccion();
    leccion_52_conteo_de_formas_y_lis();
    leccion_53_dp_2d_knapsack();
    leccion_54_matriz_comparativa_dp();

    return 0;
}

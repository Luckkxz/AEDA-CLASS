#include <iostream>
#include <vector>
#include <array>
#include <queue>
#include <span>
#include <format>
#include <algorithm>
#include <utility>
#include <limits>
#include "../01_Buildingblocks/helpers.h"

// ============================================================================
// SEMANA 14 / AEDA: TEORIA DE GRAFOS (REPRESENTACION, DFS, BFS Y RUTAS MINIMAS)
// REPASO INTEGRAL: ADJACENCY LIST vs MATRIX, DFS, TRAMPAS DE PESO, BFS, DIJKSTRA
// ============================================================================

// ============================================================================
// LECCION 55: Definicion Formal G = (V, E) y Representaciones en Memoria
// ============================================================================
void leccion_55_representaciones_de_grafos() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 55: Representacion de Grafos en C++ STL" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * TERMINOLOGIA BASICA DE GRAFOS G = (V, E):
     * - V: Conjunto de vertices (nodos). |V| = n.
     * - E: Conjunto de aristas (conexiones). |E| = m.
     * - No Dirigido: Arista {u, v} se agrega en ambos sentidos: adj[u].push_back(v) y adj[v].push_back(u).
     * - Dirigido (Digrafo): Arista (u -> v) solo se agrega en adj[u].
     * - Grado (Degree): Cantidad de aristas incidentes (en dirigidos: in-degree y out-degree).
     *
     * LAS 3 FORMAS DE REPRESENTAR UN GRAFO EN C++ (¡PREGUNTA FIJA DE EXAMEN!):
     *
     * 1. LISTA DE ADYACENCIA (La elegida por el profesor):
     *    `std::vector<std::vector<int>> adj(n + 1)` (sin pesos)
     *    `std::vector<std::vector<std::pair<int, int>>> adj(n + 1)` (con pesos: {vecino, peso})
     *    - Espacio: O(V + E).
     *    - Recorrer vecinos de u: O(deg(u)) -> Optimo para grafos dispersos (m << n^2).
     *    - Verificar si existe arista (u, v): O(deg(u)) lineal sobre los vecinos de u.
     *
     * 2. MATRIZ DE ADYACENCIA:
     *    `std::vector<std::vector<int>> mat(n + 1, std::vector<int>(n + 1, 0))`
     *    - Espacio: O(V^2) -> Inviable si V = 10^5 (requeriria ~40 GB de RAM!).
     *    - Verificar si existe arista (u, v): O(1) instantaneo.
     *    - Recorrer vecinos de u: O(V) siempre (lento si el grafo es disperso).
     *
     * 3. LISTA DE ARISTAS (Edge List):
     *    `std::vector<std::tuple<int, int, int>> edges` (u, v, peso)
     *    - Espacio: O(E). Ideal unicamente para algoritmos que ordenan aristas (ej. Kruskal).
     */

    std::cout << "Comparativa rapida de memoria para V = 100,000 y E = 200,000:" << std::endl;
    std::cout << "  - Lista de Adyacencia: O(V + E) ~ pocos MB (OPTIMO)." << std::endl;
    std::cout << "  - Matriz de Adyacencia: O(V^2) = 10^10 celdas -> ~40 GB (COLAPSA)." << std::endl;

    /*
     * PROPIEDADES FORMALES DE GRAFOS (PPT DIAPOSITIVAS 3 - 5):
     * - Handshaking Lemma: La suma de los grados de todos los vertices es siempre 2 * m.
     * - Grafo Regular: Todo nodo tiene exactamente grado constante `d`.
     * - Grafo Completo: Todo nodo tiene grado `n - 1` (total aristas m = n(n-1)/2).
     * - Arbol (Tree): Grafo conexo SIN ciclos (tiene exactamente m = n - 1 aristas).
     * - Grafo Bipartito: Sus nodos pueden colorearse con 2 colores sin que dos nodos
     *   adyacentes compartan color (equivale a NO tener ciclos de longitud impar!).
     */
}

// ============================================================================
// LECCION 56: DFS (Depth-First Search) sin Pesos, Componentes y Ciclos
// ============================================================================
static void dfsRec(int s, std::span<const std::vector<int>> adj, std::vector<bool>& visited) {
    if (visited[s]) return;
    visited[s] = true;
    std::cout << s << " ";
    for (int u : adj[s]) {
        dfsRec(u, adj, visited);
    }
}

static bool tieneCicloNoDirigido(int u, int parent, std::span<const std::vector<int>> adj, std::vector<bool>& visited) {
    visited[u] = true;
    for (int v : adj[u]) {
        if (!visited[v]) {
            if (tieneCicloNoDirigido(v, u, adj, visited)) return true;
        } else if (v != parent) {
            // Visitamos un nodo ya visitado que NO es nuestro padre directo -> ¡HAY CICLO!
            return true;
        }
    }
    return false;
}

void leccion_56_dfs_componentes_y_ciclos() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 56: DFS, Componentes Conexas y Deteccion de Ciclos" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * MECANICA DE DFS (Busquda en Profundidad):
     * - Usa recursion (Call Stack) o un `std::stack<int>` explicito.
     * - Complejidad con Lista de Adyacencia: O(V + E).
     *   (Con Matriz de Adyacencia seria O(V^2)).
     * - ¿Para que sirve DFS?
     *   1. Contar COMPONENTES CONEXAS: Iterar i = 1..V; si !visited[i], lanzar dfs(i) y comp++.
     *   2. Detectar CICLOS:
     *      - En grafo no dirigido: si encontramos un vecino `v` ya visitado y `v != parent`.
     *      - En grafo dirigido: se requieren 3 estados (0: no visitado, 1: en recursion actual, 2: finalizado).
     *   3. Ordenamiento Topologico (en DAGs).
     */

    // Grafo de clase (graphs_example_1): 1-2-3-5 y 1-4 (contiene ciclo 2-3-5)
    std::array<std::vector<int>, 6> adj{};
    adj[1] = {2, 4};
    adj[2] = {1, 3, 5};
    adj[3] = {2, 5};
    adj[4] = {1};
    adj[5] = {2, 3};

    std::vector<bool> vis(adj.size(), false);
    std::cout << "Recorrido DFS desde nodo 1: ";
    dfsRec(1, adj, vis);
    std::cout << std::endl;

    std::vector<bool> vis_ciclo(adj.size(), false);
    bool ciclo = tieneCicloNoDirigido(1, -1, adj, vis_ciclo);
    std::cout << std::format("¿El grafo contiene al menos un ciclo? -> {}", ciclo ? "SI (2-3-5-2)" : "NO") << std::endl;

    // Bipartiteness Check (2-coloreo con BFS, PPT Diapositiva 9):
    // Un grafo es bipartito ssi es 2-coloreable (sin ciclos de longitud impar).
    std::vector<int> color(adj.size(), -1);
    bool es_bipartito = true;
    std::queue<int> qb;
    color[1] = 0;
    qb.push(1);
    while (!qb.empty() && es_bipartito) {
        int u = qb.front(); qb.pop();
        for (int v : adj[u]) {
            if (color[v] == -1) {
                color[v] = 1 - color[u];
                qb.push(v);
            } else if (color[v] == color[u]) {
                es_bipartito = false; // Conflicto por ciclo impar (2-3-5)!
                break;
            }
        }
    }
    std::cout << std::format("¿El grafo es bipartito (2-coloreable)? -> {}", es_bipartito ? "SI" : "NO (ciclo impar 2-3-5)") << std::endl;
}

// ============================================================================
// LECCION 57: ¡TRAMPA DE EXAMEN! DFS con Pesos Acumulados != Camino Mas Corto
// (BASADO EN graphs_example_2 DEL PROFESOR)
// ============================================================================
using EdgePair = std::pair<int, int>; // {destino, peso}

static void dfsPonderado(int s, int acc, std::span<const std::vector<EdgePair>> adj, std::vector<bool>& vis) {
    if (vis[s]) return;
    vis[s] = true;
    std::cout << std::format("  Visitado nodo {} | Costo acumulado DFS = {}", s, acc) << std::endl;
    for (auto [u, peso] : adj[s]) {
        if (!vis[u]) {
            dfsPonderado(u, acc + peso, adj, vis);
        }
    }
}

void leccion_57_trampa_dfs_con_pesos() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 57: Trampa Clasica: DFS con Pesos != Ruta Minima" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * ¡ERROR CLASICO DE EXAMEN!:
     * En `graphs_example_2`, el profesor traza DFS acumulando pesos en un digrafo:
     *   1 -> (2, peso 5)
     *   2 -> (3, peso 7), (4, peso 6)
     *   3 -> (4, peso 5)
     *   4 -> (1, peso 2)
     *
     * Al partir de 1, DFS entra por 2 -> 3 -> 4 con costo acumulado 5 + 7 + 5 = 17!
     * Sin embargo, la ruta minima real de 1 a 4 es 1 -> 2 -> 4 con costo 5 + 6 = 11.
     *
     * CONCLUSION DE EXAMEN:
     * DFS NO minimiza costos ni distancias (depende del orden arbitrario de la lista).
     * - Para menor numero de aristas (no ponderado) -> Usar BFS.
     * - Para menor suma de pesos >= 0 (ponderado) -> Usar DIJKSTRA.
     */

    std::array<std::vector<EdgePair>, 5> adj{};
    adj[1].emplace_back(2, 5);
    adj[2].emplace_back(3, 7);
    adj[2].emplace_back(4, 6);
    adj[3].emplace_back(4, 5);
    adj[4].emplace_back(1, 2);

    std::vector<bool> vis(adj.size(), false);
    std::cout << "Traza de DFS ponderado desde 1:" << std::endl;
    dfsPonderado(1, 0, adj, vis);
    std::cout << "  -> OJO: DFS reporta 17 hacia el nodo 4, pero la ruta optima es 1->2->4 (11)!" << std::endl;
}

// ============================================================================
// LECCION 58: BFS (Breadth-First Search) y el Momento Exacto de Marcar visited
// ============================================================================
struct BfsResultRepaso {
    std::vector<int> distance;
    std::vector<bool> visited;
    std::vector<int> parents;
};

static BfsResultRepaso bfsRepaso(int init, std::span<const std::vector<int>> adj) {
    std::vector<int> distance(adj.size(), -1);
    std::vector<bool> visited(adj.size(), false);
    std::vector<int> parents(adj.size(), -1);

    visited[init] = true;
    distance[init] = 0;

    std::queue<int> q;
    q.push(init);

    while (!q.empty()) {
        int s = q.front();
        q.pop();

        for (int u : adj[s]) {
            if (visited[u]) continue;
            // ¡REGLA DE ORO DE BFS!: Marcar visited[u] = true AL ENCOLAR (push),
            // NUNCA al desencolar (pop)!
            // Si marcas al desencolar, un mismo nodo puede entrar a la cola multiples
            // veces por distintos vecinos, causando Memory Limit Exceeded / TLE!
            visited[u] = true;
            distance[u] = distance[s] + 1;
            parents[u] = s;
            q.push(u);
        }
    }
    return {std::move(distance), std::move(visited), std::move(parents)};
}

void leccion_58_bfs_niveles_y_trampa_visited() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 58: BFS, Distancias Minimas y Regla de Encolado" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * PROPIEDADES CLAVE DE BFS:
     * 1. Estructura de datos: `std::queue<int>` (FIFO).
     * 2. Explora en orden estricto de distancia creciente (capa 0, capa 1, capa 2...).
     * 3. GARANTIA DE OPTIMALIDAD: En grafos NO PONDERADOS (o peso uniforme = 1),
     *    la primera vez que BFS descubre un nodo `u`, `distance[u]` es garantizadamente
     *    el camino con MENOR NUMERO DE ARISTAS desde `init`.
     * 4. Complejidad: Tiempo O(V + E), Espacio O(V) para `distance`, `visited`, `parents` y `queue`.
     */

    std::array<std::vector<int>, 7> adj{};
    adj[1] = {4, 2};
    adj[2] = {1, 5, 3};
    adj[3] = {2, 6};
    adj[4] = {1};
    adj[5] = {2, 6};
    adj[6] = {3, 5};

    auto [dist, vis, parents] = bfsRepaso(4, adj);
    std::cout << "Distancias minimas desde el nodo 4 (grafo de clase):" << std::endl;
    for (std::size_t i = 1; i < dist.size(); ++i) {
        std::cout << std::format("  Nodo {} -> {} aristas", i, dist[i]) << std::endl;
    }
}

// ============================================================================
// LECCION 59: Reconstruccion de Caminos en BFS y Salto a Dijkstra
// ============================================================================
void leccion_59_reconstruccion_y_dijkstra() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 59: Reconstruccion de Ruta (parents) y Dijkstra" << std::endl;
    std::cout << "==================================================" << std::endl;

    /*
     * 1. RECONSTRUCCION DE RUTA EN BFS (describe_path del profesor):
     *    - Cada vez que descubrimos `u` desde `s`, guardamos `parents[u] = s`.
     *    - Empezando en `target`, seguimos `i = parents[i]` hasta llegar a `-1`.
     *    - Como el camino sale invertido (target -> ... -> init), aplicamos
     *      `std::ranges::reverse(path)` (C++20).
     *    - OJO: Si `distance[target] == -1`, el destino es INALCANZABLE.
     *
     * 2. ¿CUANDO USAR DIJKSTRA EN LUGAR DE BFS?
     *    - Cuando las aristas tienen PESOS DISTINTOS (no negativos: w >= 0).
     *    - Se reemplaza `std::queue<int>` por `std::priority_queue` (Min-Heap)
     *      de pares `{distancia, nodo}` usando `std::greater<>`.
     *    - Complejidad de Dijkstra con `priority_queue`: O((V + E) log V).
     *    - ¡TRAMPA!: Dijkstra NO funciona correctamente si hay aristas con PESO NEGATIVO.
     */

    std::array<std::vector<int>, 7> adj{};
    adj[1] = {4, 2};
    adj[2] = {1, 5, 3};
    adj[3] = {2, 6};
    adj[4] = {1};
    adj[5] = {2, 6};
    adj[6] = {3, 5};

    auto [dist, vis, parents] = bfsRepaso(4, adj);
    int target = 5;

    std::vector<int> path;
    for (int i = target; i != -1; i = parents[i]) {
        path.push_back(i);
    }
    std::ranges::reverse(path);

    std::cout << std::format("Camino mas corto de 4 a {} ({} aristas): ", target, dist[target]);
    for (int u : path) std::cout << u << " ";
    std::cout << std::endl;

    // Mini demo de Dijkstra sobre el digrafo ponderado de la Leccion 57 (1 -> 4)
    std::array<std::vector<EdgePair>, 5> w_adj{};
    w_adj[1].emplace_back(2, 5);
    w_adj[2].emplace_back(3, 7);
    w_adj[2].emplace_back(4, 6);
    w_adj[3].emplace_back(4, 5);
    w_adj[4].emplace_back(1, 2);

    const int INF = std::numeric_limits<int>::max() / 2;
    std::vector<int> d(5, INF);
    using P = std::pair<int, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> pq;
    d[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();
        if (du > d[u]) continue; // Lazy deletion
        for (auto [v, w] : w_adj[u]) {
            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                pq.push({d[v], v});
            }
        }
    }
    std::cout << std::format("Dijkstra de 1 a 4 en el grafo ponderado: costo minimo = {} (1->2->4)", d[4]) << std::endl;
}

// ============================================================================
// LECCION 60: Gran Matriz Comparativa de Grafos (EXAMEN FINAL)
// ============================================================================
void leccion_60_matriz_comparativa_grafos() {
    std::cout << "\n==================================================" << std::endl;
    std::cout << "LECCION 60: Matriz Comparativa de Grafos (Final)" << std::endl;
    std::cout << "==================================================" << std::endl;

    std::cout << R"(
+-----------------------+------------------------+-------------------------+--------------------------+
| CRITERIO              | DFS                    | BFS                     | DIJKSTRA (Min-Heap)      |
+-----------------------+------------------------+-------------------------+--------------------------+
| Estructura Auxiliar   | Stack (o Recursion)    | std::queue (FIFO)       | std::priority_queue      |
| Complejidad (AdjList) | O(V + E)               | O(V + E)                | O((V + E) log V)         |
| Complejidad (Matrix)  | O(V^2)                 | O(V^2)                  | O(V^2)                   |
| Camino mas corto?     | NO                     | SI (solo sin pesos)     | SI (pesos >= 0)          |
| Uso tipico            | Ciclos, Componentes    | Distancia min (aristas) | Ruta optima ponderada    |
+-----------------------+------------------------+-------------------------+--------------------------+
)" << std::endl;

    std::cout << "PREGUNTAS FIJAS DE EXAMEN FINAL:" << std::endl;
    std::cout << "1. ¿Por que marcar `visited[u] = true` al ENCOLAR en BFS y no al DESENCOLAR?" << std::endl;
    std::cout << "   -> Para evitar que un mismo nodo sea encolado multiples veces por distintos vecinos." << std::endl;
    std::cout << "2. ¿Garantiza DFS encontrar el camino de menor costo en un grafo ponderado?" << std::endl;
    std::cout << "   -> NO. DFS solo sigue la primera rama disponible segun el orden de la lista de adyacencia." << std::endl;
    std::cout << "3. ¿Que complejidad tiene BFS usando Matriz de Adyacencia vs Lista de Adyacencia?" << std::endl;
    std::cout << "   -> Matriz: O(V^2). Lista de Adyacencia: O(V + E)." << std::endl;
}

int main() {
    std::cout << "===========================================================" << std::endl;
    std::cout << "        REPASO AEDA - SEMANA 14: GRAFOS (DFS & BFS)        " << std::endl;
    std::cout << "===========================================================" << std::endl;

    leccion_55_representaciones_de_grafos();
    leccion_56_dfs_componentes_y_ciclos();
    leccion_57_trampa_dfs_con_pesos();
    leccion_58_bfs_niveles_y_trampa_visited();
    leccion_59_reconstruccion_y_dijkstra();
    leccion_60_matriz_comparativa_grafos();

    return 0;
}

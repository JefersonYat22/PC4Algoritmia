#include <iostream>
#include <queue>

using namespace std;

// ============================================================================
// RECORRIDO EN ANCHURA (BFS - Breadth-First Search)
// Implementacion en C++ basada fielmente en el Capitulo 9 (Secciones 9.2 - 9.3)
// del libro (Programming Challenges / The Algorithm Design Manual - S. Skiena).
//
// Incluye traza didactica paso a paso (cola, descubiertos, procesados, padres
// y niveles) sincronizada con el simulador HTML de la exposicion.
// ============================================================================

// Constantes del libro (Seccion 9.2)
const int MAXV = 100;       // Numero maximo de vertices
const int MAXDEGREE = 50;   // Maximo grado de salida (vecinos) por vertice

// Estructura del grafo usando "Lista de adyacencias como matriz" (Seccion 9.2)
struct Graph {
    int edges[MAXV + 1][MAXDEGREE]; // Fila x guarda los vecinos del vertice x
    int degree[MAXV + 1];           // Cantidad actual de vecinos de cada vertice
    int nvertices;                  // Numero de vertices en el grafo (numerados 1..nvertices)
    int nedges;                     // Numero total de arcos en el grafo
};

// Arreglos globales de estado para el recorrido (Seccion 9.3.1)
// Usamos [MAXV + 1] para indexar del 1 al MAXV sin desbordar el arreglo.
bool processed[MAXV + 1];   // true si ya terminamos de revisar todos los vecinos del vertice
bool discovered[MAXV + 1];  // true si el vertice ya fue visitado/descubierto al menos una vez
int parent[MAXV + 1];       // Guarda quien descubrio a cada vertice (arbol de descubrimiento)
int dist_nivel[MAXV + 1];   // Extra didactico: distancia en arcos (nivel) desde start

// ----------------------------------------------------------------------------
// Funciones de construccion e impresion del grafo (Seccion 9.2)
// ----------------------------------------------------------------------------

void initialize_graph(Graph* g) {
    g->nvertices = 0;
    g->nedges = 0;
    for (int i = 1; i <= MAXV; i++) {
        g->degree[i] = 0;
    }
}

void insert_edge(Graph* g, int x, int y, bool directed) {
    if (g->degree[x] >= MAXDEGREE) {
        cout << "Advertencia: insercion (" << x << ", " << y
             << ") excede el grado maximo (" << MAXDEGREE << ")\n";
        return;
    }

    g->edges[x][g->degree[x]] = y;
    g->degree[x]++;

    if (directed == false) {
        insert_edge(g, y, x, true);
    } else {
        g->nedges++;
    }
}

void read_graph(Graph* g, bool directed) {
    int m, x, y;
    initialize_graph(g);
    cin >> g->nvertices >> m;
    for (int i = 1; i <= m; i++) {
        cin >> x >> y;
        insert_edge(g, x, y, directed);
    }
}

void print_graph(Graph* g) {
    for (int i = 1; i <= g->nvertices; i++) {
        cout << "  " << i << ":";
        for (int j = 0; j < g->degree[i]; j++) {
            cout << " " << g->edges[i][j];
        }
        cout << "\n";
    }
}

// ----------------------------------------------------------------------------
// Inicializacion y funciones personalizables del recorrido (Seccion 9.3.1 - 9.3.2)
// ----------------------------------------------------------------------------

void initialize_search(Graph* g) {
    for (int i = 1; i <= g->nvertices; i++) {
        processed[i] = false;
        discovered[i] = false;
        parent[i] = -1;
        dist_nivel[i] = -1;
    }
}

bool valid_edge(int y) {
    (void)y;
    return true;
}

void process_vertex(int v) {
    cout << "Procesando v = " << v << " (Nivel " << dist_nivel[v] << ")\n";
}

void process_edge(int x, int y) {
    cout << "    [process_edge] (" << x << ", " << y << ")\n";
}

// Helper didactico: imprime la cola sin alterar la cola original
void print_queue(queue<int> q) {
    cout << "    Cola actual: [ ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << "]\n";
}

// Helper didactico: imprime un resumen compacto del arreglo parent[]
void print_parent_report(Graph* g) {
    cout << "    parent[]:    ";
    for (int i = 1; i <= g->nvertices; i++) {
        cout << i << ":" << parent[i] << " ";
    }
    cout << "\n";
}

// ----------------------------------------------------------------------------
// Algoritmo principal: BFS (Seccion 9.3.1)
// Usa una COLA (FIFO) para explorar el grafo por niveles desde start.
// ----------------------------------------------------------------------------
void bfs(Graph* g, int start) {
    queue<int> q;
    int v, y;
    int paso = 0;

    q.push(start);
    discovered[start] = true;
    dist_nivel[start] = 0;

    cout << "[Inicio] Encola raiz " << start << " (discovered[" << start << "] = true)\n";
    print_queue(q);

    while (!q.empty()) {
        paso++;
        v = q.front();
        q.pop();

        cout << "\n[Paso " << paso << "] ";
        process_vertex(v);
        processed[v] = true;

        for (int i = 0; i < g->degree[v]; i++) {
            y = g->edges[v][i];

            if (valid_edge(y) == true) {
                if (discovered[y] == false) {
                    q.push(y);
                    discovered[y] = true;
                    parent[y] = v;
                    dist_nivel[y] = dist_nivel[v] + 1;
                    cout << "  + Vecino " << y << ": NUEVO -> encola, parent[" << y
                         << "] = " << v << ", nivel = " << dist_nivel[y] << "\n";
                } else {
                    cout << "  - Vecino " << y << ": ya descubierto (parent[" << y
                         << "] sigue en " << parent[y] << ")\n";
                }

                if (processed[y] == false) {
                    process_edge(v, y);
                } else {
                    cout << "    (arco (" << v << ", " << y << ") ignorado: "
                         << y << " ya esta procesado)\n";
                }
            }
        }

        print_queue(q);
        print_parent_report(g);
    }
}

// ----------------------------------------------------------------------------
// Reconstruccion del camino mas corto usando parent[] (Seccion 9.3.3)
// ----------------------------------------------------------------------------
void find_path(int start, int end, int parents[]) {
    if ((start == end) || (end == -1)) {
        cout << start;
    } else {
        find_path(start, parents[end], parents);
        cout << " " << end;
    }
}

// ----------------------------------------------------------------------------
// Programa de prueba con grafo ejemplificativo de 10 vertices
// ----------------------------------------------------------------------------
int main() {
    Graph g;
    initialize_graph(&g);

    // Grafo NO dirigido de 10 vertices (12 arcos) disenado para mostrar:
    //   - Expansion exacta por niveles (Nivel 0..4)
    //   - Arcos transversales dentro de un mismo nivel: (2, 3) y (5, 6)
    //   - Arco entre niveles que no sobrescribe parent[]: (10, 9)
    //   - Camino corto (1->4->7->10, 3 arcos) vs desvio largo (1->2->5->8->9->10, 5 arcos)
    //
    //             [1]                 (Nivel 0)
    //          /   |   \
    //       [2]---[3]  [4]            (Nivel 1)
    //        |     |    |
    //       [5]---[6]  [7]            (Nivel 2)
    //        |          |
    //       [8]        [10]           (Nivel 3)
    //         \       /
    //            [9]                  (Nivel 4)
    //
    g.nvertices = 10;
    insert_edge(&g, 1, 2, false);
    insert_edge(&g, 1, 3, false);
    insert_edge(&g, 1, 4, false);
    insert_edge(&g, 2, 3, false);
    insert_edge(&g, 2, 5, false);
    insert_edge(&g, 3, 6, false);
    insert_edge(&g, 4, 7, false);
    insert_edge(&g, 5, 6, false);
    insert_edge(&g, 5, 8, false);
    insert_edge(&g, 7, 10, false);
    insert_edge(&g, 8, 9, false);
    insert_edge(&g, 9, 10, false);

    // Para leer por consola en su lugar, usa:
    // read_graph(&g, false);

    cout << "=== GRAFO DE EJEMPLO BFS (V = " << g.nvertices
         << ", E = " << g.nedges << ") ===\n";
    print_graph(&g);

    cout << "\n=== RECORRIDO BFS PASO A PASO (raiz = 1) ===\n";
    initialize_search(&g);
    bfs(&g, 1);

    cout << "\n=== REPORTE FINAL DE ESTADOS Y PADRES ===\n";
    cout << "Vertice:    ";
    for (int i = 1; i <= g.nvertices; i++) cout << i << "\t";
    cout << "\ndiscovered: ";
    for (int i = 1; i <= g.nvertices; i++) cout << (discovered[i] ? "T" : "F") << "\t";
    cout << "\nprocessed:  ";
    for (int i = 1; i <= g.nvertices; i++) cout << (processed[i] ? "T" : "F") << "\t";
    cout << "\nparent:     ";
    for (int i = 1; i <= g.nvertices; i++) cout << parent[i] << "\t";
    cout << "\nnivel:      ";
    for (int i = 1; i <= g.nvertices; i++) cout << dist_nivel[i] << "\t";
    cout << "\n";

    cout << "\n=== CAMINOS MAS CORTOS DESDE 1 (Seccion 9.3.3) ===\n";
    if (discovered[10]) {
        cout << "Camino minimo de 1 a 10 (" << dist_nivel[10] << " arcos): ";
        find_path(1, 10, parent);
        cout << "\n";
    }
    if (discovered[9]) {
        cout << "Camino minimo de 1 a 9  (" << dist_nivel[9] << " arcos): ";
        find_path(1, 9, parent);
        cout << "\n";
    }

    return 0;
}

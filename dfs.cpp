#include <iostream>

using namespace std;

// ============================================================================
// RECORRIDO EN PROFUNDIDAD (DFS - Depth-First Search)
// Implementacion en C++ basada fielmente en el Capitulo 9 (Secciones 9.2 y 9.4)
// del libro (Programming Challenges / The Algorithm Design Manual - S. Skiena).
//
// Incluye traza didactica paso a paso (pila de recursion, backtracking,
// deteccion de ciclos e islas) sincronizada con el simulador HTML.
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

// Arreglos globales de estado para el recorrido (Secciones 9.3.1 y 9.4)
bool processed[MAXV + 1];   // true cuando terminan todas las llamadas recursivas de v
bool discovered[MAXV + 1];  // true cuando el vertice ya fue visitado al menos una vez
int parent[MAXV + 1];       // Guarda quien descubrio a cada vertice (bosque DFS)
bool finished = false;      // Bandera del libro (Seccion 9.4) para cortar la busqueda antes

// Variables didacticas solo para imprimir la traza con claridad
int rec_depth = 0;          // Profundidad actual de la pila de llamadas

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
// Inicializacion y funciones auxiliares del recorrido (Secciones 9.3.3 y 9.4)
// ----------------------------------------------------------------------------

void indent_print(int d) {
    for (int i = 0; i < d; i++) cout << "  ";
}

void initialize_search(Graph* g) {
    for (int i = 1; i <= g->nvertices; i++) {
        processed[i] = false;
        discovered[i] = false;
        parent[i] = -1;
    }
    finished = false;
    rec_depth = 0;
}

bool valid_edge(int y) {
    (void)y;
    return true;
}

void process_vertex(int v) {
    indent_print(rec_depth);
    cout << "[Entra] dfs(" << v << ") -> discovered[" << v
         << "] = true, parent[" << v << "] = " << parent[v] << "\n";
}

// Reconstruye el camino desde 'start' hasta 'end' usando parent[] (Seccion 9.3.3)
void find_path(int start, int end, int parents[]) {
    if ((start == end) || (end == -1)) {
        cout << start;
    } else {
        find_path(start, parents[end], parents);
        cout << " " << end;
    }
}

// En DFS sobre grafos no dirigidos (Seccion 9.4.1), si 'y' ya esta descubierto
// pero aun no ha sido procesado (sigue en la pila), existen dos casos:
//   1) parent[x] == y -> arco del arbol visto de regreso hacia el padre directo.
//   2) parent[x] != y -> arco hacia atras (back edge) -> CICLO!
void process_edge(int x, int y) {
    indent_print(rec_depth + 1);
    if (parent[x] != y) {
        cout << "[CICLO ENCONTRADO!] Arco hacia atras (" << x << ", " << y << "): ";
        find_path(y, x, parent);
        cout << "\n";

        // Descomenta para detener el DFS en el primer ciclo (pagina 11 del libro):
        // finished = true;
    } else {
        cout << "(arco del arbol de regreso a su padre " << y << ")\n";
    }
}

// ----------------------------------------------------------------------------
// Algoritmo principal: DFS (Seccion 9.4)
// Usa RECURSION (pila de llamadas implicita / LIFO): profundiza por una rama
// hasta no tener salida y luego retrocede (backtracking).
// ----------------------------------------------------------------------------
void dfs(Graph* g, int v) {
    int y;

    if (finished) return;

    discovered[v] = true;
    process_vertex(v);

    for (int i = 0; i < g->degree[v]; i++) {
        y = g->edges[v][i];

        if (valid_edge(y) == true) {
            if (discovered[y] == false) {
                indent_print(rec_depth + 1);
                cout << "-> Profundiza de " << v << " a " << y
                     << " (parent[" << y << "] = " << v << ")\n";
                parent[y] = v;
                rec_depth++;
                dfs(g, y);
                rec_depth--;
            } else {
                if (processed[y] == false) {
                    process_edge(v, y);
                } else {
                    indent_print(rec_depth + 1);
                    cout << ". Vecino " << y << " ya fue procesado (se ignora)\n";
                }
            }
        }

        if (finished) return;
    }

    processed[v] = true;
    indent_print(rec_depth);
    cout << "[Sale / Backtrack] processed[" << v << "] = true";
    if (parent[v] != -1) {
        cout << ", retrocede a padre " << parent[v] << "\n";
    } else {
        cout << " (fin de raiz)\n";
    }
}

// ----------------------------------------------------------------------------
// Aplicacion del libro (Seccion 9.4.2): Componentes conexas (Islas)
// El bucle externo revisa todos los vertices 1..nvertices y lanza un nuevo DFS
// por cada vertice que siga sin descubrirse.
// ----------------------------------------------------------------------------
void connected_components(Graph* g) {
    int c = 0;

    initialize_search(g);

    for (int i = 1; i <= g->nvertices; i++) {
        if (discovered[i] == false) {
            c = c + 1;
            cout << "\n=== COMPONENTE (ISLA) #" << c
                 << " - inicia desde vertice " << i << " ===\n";
            dfs(g, i);
        } else {
            cout << "[for externo] i = " << i
                 << " ya fue descubierto en una isla anterior (se salta)\n";
        }
    }

    cout << "\nTotal de islas (componentes conexas) encontradas: " << c << "\n";
}

// ----------------------------------------------------------------------------
// Programa de prueba con grafo ejemplificativo de 10 vertices y 3 islas
// ----------------------------------------------------------------------------
int main() {
    Graph g;
    initialize_graph(&g);

    // Grafo NO dirigido de 10 vertices (8 arcos) dividido en 3 islas:
    //
    //   Isla 1 (vertices 1..6): muestra rama profunda sin salida (4->5),
    //   backtracking (5->4->2) y deteccion de ciclo con arco hacia atras (6->1):
    //       1 --- 2 --- 4 --- 5
    //       |     |
    //       6 --- 3
    //
    //   Isla 2 (vertices 7..9): arbol en V sin ciclos (backtrack 8->7->9):
    //       8 --- 7 --- 9
    //
    //   Isla 3 (vertice 10): vertice aislado sin arcos:
    //       10
    //
    g.nvertices = 10;

    // Isla 1
    insert_edge(&g, 1, 2, false);
    insert_edge(&g, 2, 4, false);
    insert_edge(&g, 4, 5, false);
    insert_edge(&g, 2, 3, false);
    insert_edge(&g, 3, 6, false);
    insert_edge(&g, 6, 1, false);

    // Isla 2
    insert_edge(&g, 7, 8, false);
    insert_edge(&g, 7, 9, false);

    // Isla 3: el vertice 10 queda aislado (sin arcos)

    // Para leer por consola en su lugar, usa:
    // read_graph(&g, false);

    cout << "=== GRAFO DE EJEMPLO DFS (V = " << g.nvertices
         << ", E = " << g.nedges << ") ===\n";
    print_graph(&g);

    cout << "\n=== RECORRIDO DFS + ISLAS + CICLOS PASO A PASO ===\n";
    connected_components(&g);

    cout << "\n=== REPORTE FINAL DE ESTADOS Y PADRES (bosque DFS) ===\n";
    cout << "Vertice:    ";
    for (int i = 1; i <= g.nvertices; i++) cout << i << "\t";
    cout << "\ndiscovered: ";
    for (int i = 1; i <= g.nvertices; i++) cout << (discovered[i] ? "T" : "F") << "\t";
    cout << "\nprocessed:  ";
    for (int i = 1; i <= g.nvertices; i++) cout << (processed[i] ? "T" : "F") << "\t";
    cout << "\nparent:     ";
    for (int i = 1; i <= g.nvertices; i++) cout << parent[i] << "\t";
    cout << "\n(Nota: cada -1 en parent[] es la raiz de una isla distinta)\n";

    return 0;
}

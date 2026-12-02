#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <cstdint>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
using namespace std::chrono;

// Temporizador de alta resolucion (sub-microsegundo en Windows MinGW)
double get_time_ms() {
#ifdef _WIN32
    static LARGE_INTEGER freq = []() {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (static_cast<double>(counter.QuadPart) * 1000.0) / static_cast<double>(freq.QuadPart);
#else
    return duration<double, milli>(high_resolution_clock::now().time_since_epoch()).count();
#endif
}

// ============================================================================
// BENCHMARK POR CONSOLA: COMPLEJIDAD DE DFS (LISTA VS MATRIZ DE ADYACENCIA)
// Permite ingresar pares (V E) desde consola y mide operaciones reales
// y tiempo promedio (ms) para comprobar O(V + E) frente a O(V^2).
// ============================================================================

struct SimpleRNG {
    uint64_t state;
    SimpleRNG(uint64_t seed = 20261202ULL) : state(seed) {}
    uint64_t next() {
        state = state * 6364136223846793005ULL + 1442695040888963407ULL;
        return state;
    }
    int next_range(int lo, int hi) {
        return lo + static_cast<int>(next() % static_cast<uint64_t>(hi - lo + 1));
    }
};

void build_random_graph(int V, long long E,
                        vector< vector<int> >& adj,
                        vector< vector<unsigned char> >& mat) {
    adj.assign(V + 1, vector<int>());
    mat.assign(V + 1, vector<unsigned char>(V + 1, 0));

    SimpleRNG rng(42 + static_cast<uint64_t>(V) * 131ULL + static_cast<uint64_t>(E));
    long long added = 0;

    // 1) Arbol generador aleatorio si E >= V - 1 (evita pila profunda lineal)
    if (E >= V - 1) {
        for (int i = 2; i <= V; i++) {
            int p = rng.next_range(1, i - 1);
            mat[i][p] = mat[p][i] = 1;
            adj[i].push_back(p);
            adj[p].push_back(i);
            added++;
        }
    }

    // 2) Arcos aleatorios restantes sin duplicados ni lazos
    long long max_attempts = E * 4 + 1000;
    long long attempts = 0;
    while (added < E && attempts < max_attempts) {
        attempts++;
        int u = rng.next_range(1, V);
        int v = rng.next_range(1, V);
        if (u != v && mat[u][v] == 0) {
            mat[u][v] = mat[v][u] = 1;
            adj[u].push_back(v);
            adj[v].push_back(u);
            added++;
        }
    }

    // 3) Completado lineal en grafos muy densos
    for (int u = 1; u <= V && added < E; u++) {
        for (int v = u + 1; v <= V && added < E; v++) {
            if (mat[u][v] == 0) {
                mat[u][v] = mat[v][u] = 1;
                adj[u].push_back(v);
                adj[v].push_back(u);
                added++;
            }
        }
    }
}

void dfs_lista_rec(int v,
                   const vector< vector<int> >& adj,
                   vector<unsigned char>& discovered,
                   vector<unsigned char>& processed,
                   vector<int>& parent,
                   long long& ops,
                   int& visited_count) {
    discovered[v] = 1;
    visited_count++;
    ops++; // Entrada al vertice v

    for (size_t i = 0; i < adj[v].size(); i++) {
        ops++; // Inspeccion del arco (v, y)
        int y = adj[v][i];
        if (!discovered[y]) {
            parent[y] = v;
            dfs_lista_rec(y, adj, discovered, processed, parent, ops, visited_count);
        }
    }
    processed[v] = 1;
}

long long dfs_lista(int V, const vector< vector<int> >& adj, int& visited_count, int& components) {
    vector<unsigned char> discovered(V + 1, 0);
    vector<unsigned char> processed(V + 1, 0);
    vector<int> parent(V + 1, -1);
    long long ops = 0;
    visited_count = 0;
    components = 0;

    for (int i = 1; i <= V; i++) {
        if (!discovered[i]) {
            components++;
            dfs_lista_rec(i, adj, discovered, processed, parent, ops, visited_count);
        }
    }
    return ops;
}

void dfs_matriz_rec(int v,
                    int V,
                    const vector< vector<unsigned char> >& mat,
                    vector<unsigned char>& discovered,
                    vector<unsigned char>& processed,
                    vector<int>& parent,
                    long long& ops,
                    int& visited_count) {
    discovered[v] = 1;
    visited_count++;
    ops++; // Entrada al vertice v

    for (int y = 1; y <= V; y++) {
        ops++; // Inspeccion de celda mat[v][y]
        if (mat[v][y] == 1 && !discovered[y]) {
            parent[y] = v;
            dfs_matriz_rec(y, V, mat, discovered, processed, parent, ops, visited_count);
        }
    }
    processed[v] = 1;
}

long long dfs_matriz(int V, const vector< vector<unsigned char> >& mat, int& visited_count, int& components) {
    vector<unsigned char> discovered(V + 1, 0);
    vector<unsigned char> processed(V + 1, 0);
    vector<int> parent(V + 1, -1);
    long long ops = 0;
    visited_count = 0;
    components = 0;

    for (int i = 1; i <= V; i++) {
        if (!discovered[i]) {
            components++;
            dfs_matriz_rec(i, V, mat, discovered, processed, parent, ops, visited_count);
        }
    }
    return ops;
}

int main() {
    cout << "=== ANALISIS EXPERIMENTAL DFS: LISTA O(V+E) VS MATRIZ O(V^2) ===\n";
    cout << "Ingresa pares 'V E' por consola (ej: 1000 3000). Ingresa '0 0' para salir.\n";
    cout << "(Limite recomendado: V <= 6000 para evitar desbordamiento de memoria/pila)\n\n";

    cout << left
         << setw(8) << "V"
         << setw(10) << "E"
         << setw(14) << "Ops_Lista"
         << setw(14) << "T_Lista(ms)"
         << setw(14) << "Ops_Matriz"
         << setw(14) << "T_Matriz(ms)"
         << setw(10) << "Speedup" << "\n";
    cout << string(84, '-') << "\n";

    int V;
    long long E;
    while (cin >> V >> E) {
        if (V <= 0) break;
        if (V > 6000) {
            cout << "[Aviso] V=" << V << " omitido (excede limite seguro 6000 para matriz V x V).\n";
            continue;
        }

        long long maxE = static_cast<long long>(V) * (V - 1) / 2;
        if (E < 0) E = 0;
        if (E > maxE) E = maxE;

        vector< vector<int> > adj;
        vector< vector<unsigned char> > mat;
        build_random_graph(V, E, adj, mat);

        const int REPS_LIST = 200;
        const int REPS_MAT = 10;

        int vis_l = 0, vis_m = 0, comp_l = 0, comp_m = 0;
        long long ops_l = 0, ops_m = 0;

        // Calentamiento de cache
        ops_l = dfs_lista(V, adj, vis_l, comp_l);
        ops_m = dfs_matriz(V, mat, vis_m, comp_m);

        double t1 = get_time_ms();
        for (int r = 0; r < REPS_LIST; r++) {
            ops_l = dfs_lista(V, adj, vis_l, comp_l);
        }
        double t2 = get_time_ms();
        double ms_list = (t2 - t1) / REPS_LIST;

        double t3 = get_time_ms();
        for (int r = 0; r < REPS_MAT; r++) {
            ops_m = dfs_matriz(V, mat, vis_m, comp_m);
        }
        double t4 = get_time_ms();
        double ms_mat = (t4 - t3) / REPS_MAT;

        double speedup = (ms_list > 1e-9) ? (ms_mat / ms_list) : 0.0;

        cout << left
             << setw(8) << V
             << setw(10) << E
             << setw(14) << ops_l
             << setw(14) << fixed << setprecision(4) << ms_list
             << setw(14) << ops_m
             << setw(14) << fixed << setprecision(4) << ms_mat
             << fixed << setprecision(2) << speedup << "x\n";
    }

    return 0;
}

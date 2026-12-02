# Recorridos en Grafos: BFS y DFS (Grupo 2 · SW305)

**Universidad Nacional de Ingeniería (UNI) · FIIS**  
**Curso:** Algoritmia y Estructuras de Datos Avanzadas (`SW305`) · Ciclo `2026-2`  
**Docente:** Dr. J. Medianero Acosta  
**Integrantes:** Mendoza Oscanoa, Percy Saul · Beltran Mendoza, Jean Paul Tomas · Medrano Chero, Luis Michell · Cuello Inche, Manuel Benito · Yataco Huasasquiche, Jeferson Snyder · Tucto Lozano, John Piero  

---

## 1 · ¿Qué debe estudiar cada integrante? (Guía rápida por rol)

> **⚠️ IMPORTANTE — No confundir los archivos de código:**
> - **Para estudiar/exponer los algoritmos del libro:** usen **solo** [`bfs.cpp`](bfs.cpp) y [`dfs.cpp`](dfs.cpp).
> - **Para las pruebas y gráficas de complejidad:** [`bfs_complejidad.cpp`](bfs_complejidad.cpp) y [`dfs_complejidad.cpp`](dfs_complejidad.cpp) se crearon **únicamente** para medir tiempos y operaciones por consola; **no** los expliquen como el algoritmo principal.

| Bloque en la exposición | Expositor | Láminas HTML | Qué archivos estudiar (en orden) |
|---|---|---|---|
| **1 · Explicación General BFS** | Percy Mendoza | `03` – `04` | 1. [`guia_teoria_general_bfs_dfs.md`](guia_teoria_general_bfs_dfs.md) *(Sección 1)*<br>2. [`guion_exposicion.md`](guion_exposicion.md) *(Bloque 1)* |
| **2 · Algoritmo BFS** | Jean Paul Beltran | `05` – `07` | 1. [`bfs.cpp`](bfs.cpp) *(código comentado fiel al libro)*<br>2. Simulador de la `Lámina 07` en la presentación HTML<br>3. [`guion_exposicion.md`](guion_exposicion.md) *(Bloque 2)* |
| **3 · Complejidad BFS** | Luis Medrano | `08` – `09` | 1. [`reporte_complejidad.md`](reporte_complejidad.md) *(Secciones 1, 2A y 3)*<br>2. [`guion_exposicion.md`](guion_exposicion.md) *(Bloque 3)* |
| **4 · Explicación General DFS** | Manuel Cuello | `10` – `11` | 1. [`guia_teoria_general_bfs_dfs.md`](guia_teoria_general_bfs_dfs.md) *(Sección 2)*<br>2. [`guion_exposicion.md`](guion_exposicion.md) *(Bloque 4)* |
| **5 · Algoritmo DFS** | Jeferson Yataco | `12` – `14` | 1. [`dfs.cpp`](dfs.cpp) *(código comentado fiel al libro)*<br>2. Simulador de la `Lámina 14` en la presentación HTML<br>3. [`guion_exposicion.md`](guion_exposicion.md) *(Bloque 5)* |
| **6 · Complejidad DFS + Cierre** | John Tucto | `15` – `17` | 1. [`reporte_complejidad.md`](reporte_complejidad.md) *(Secciones 1, 2B y 3)*<br>2. [`guion_exposicion.md`](guion_exposicion.md) *(Bloque 6 y Cierre)* |

---

## 2 · Contenido del repositorio

| Archivo | Descripción y propósito |
|---|---|
| [`backtracking_y_podas_de_optimizaci_n_presentaci_n_interactiva (1).html`](backtracking_y_podas_de_optimizaci_n_presentaci_n_interactiva%20%281%29.html) | **Presentación interactiva (17 láminas 16:9).** Incluye teoría, códigos C++ copiables, simuladores paso a paso de BFS y DFS con reportador en vivo (`disc[]`, `proc[]`, `parent[]`, `nivel[]`, Cola/Pila) y gráficas experimentales interactivas (`Tiempo (µs)` / `Ops (V+2E)`). |
| [`bfs.cpp`](bfs.cpp) | **Implementación didáctica de BFS** fiel al Capítulo 9 del libro (Secc. `9.2`–`9.3`) con grafo de 10 vértices y 12 arcos, traza paso a paso y reconstrucción de camino mínimo (`find_path`). |
| [`dfs.cpp`](dfs.cpp) | **Implementación didáctica de DFS** fiel al Capítulo 9 del libro (Secc. `9.2`, `9.4`) con grafo de 10 vértices en 3 islas, backtracking, detección de ciclos (arcos hacia atrás) y `connected_components`. |
| [`bfs_complejidad.cpp`](bfs_complejidad.cpp) | **Benchmark por consola para BFS** (`cin >> V >> E`): compara tiempos y operaciones reales entre Lista de Adyacencias `O(V + E)` y Matriz de Adyacencias `O(V²)`. |
| [`dfs_complejidad.cpp`](dfs_complejidad.cpp) | **Benchmark por consola para DFS** (`cin >> V >> E`): compara tiempos y operaciones reales entre Lista de Adyacencias `O(V + E)` y Matriz de Adyacencias `O(V²)`. |
| [`guia_teoria_general_bfs_dfs.md`](guia_teoria_general_bfs_dfs.md) | Resumen conceptual sin código C++ para exponer las definiciones generales de BFS y DFS. |
| [`reporte_complejidad.md`](reporte_complejidad.md) | Explicación simple de complejidad, datos experimentales reales, gráficas Mermaid y guion para las láminas `08–09` y `15–16`. |
| [`guion_exposicion.md`](guion_exposicion.md) | Guion sugerido lámina por lámina (`01` a `17`) con acciones en los simuladores. |
| [`.gitignore`](.gitignore) | Ignora los binarios compilados (`*.exe`). |

---

## 3 · Documentación técnica para el Informe Escrito

Esta sección concentra toda la información técnica, teórica y experimental del proyecto para redactar el informe formal del grupo.

### 3.1 · Marco teórico estudiado (Libro base: Cap. 9, S. Skiena y M. Revilla)
Se estudió el **Capítulo 9: Recorridos en grafos** (*Programming Challenges / The Algorithm Design Manual*, secciones `9.1` a `9.4`):

- **Definición y taxonomía (`9.1`):** Un grafo `G = (V, E)` consta de un conjunto de `V` vértices (`n`) y `E` arcos (`m`). Se trabajó principalmente con grafos **no dirigidos**, **no ponderados** y **simples**.
- **Estructura de datos (`9.2`):** Se utilizó la representación de **lista de adyacencias implementada sobre matriz estática** (`struct Graph`):
  - `edges[MAXV + 1][MAXDEGREE]`: cada fila `x` guarda los vértices adyacentes a `x`.
  - `degree[MAXV + 1]`: grado de salida (cantidad actual de vecinos) de cada vértice.
  - `nvertices` y `nedges`: contadores globales de vértices (`1..nvertices`) y arcos.
  - Constantes base del libro: `MAXV = 100`, `MAXDEGREE = 50`. *(Nota de implementación en C++: los arreglos globales de estado usan tamaño `MAXV + 1` en lugar de `MAXV` para indexar del `1` al `MAXV` sin desbordamiento).*
- **Máquina de estados del recorrido (`9.3.1`):**
  - `discovered[v]`: el vértice ya fue visitado al menos una vez (impide reencolar o entrar en ciclos infinitos).
  - `processed[v]`: ya se inspeccionaron todos los vecinos de `v` (evita procesar un arco dos veces en grafos no dirigidos).
  - `parent[v]`: vértice desde el cual se descubrió `v` (`-1` si es raíz o no descubierto). Forma el **árbol/bosque de descubrimiento**.
- **Hooks modulares (`9.3.2`):** `valid_edge()`, `process_vertex()` y `process_edge()` desacoplan la lógica del problema respecto al algoritmo de recorrido.

### 3.2 · Algoritmos y casos de prueba didácticos

#### A. Búsqueda en Anchura — BFS ([`bfs.cpp`](bfs.cpp))
- **Mecanismo:** Utiliza una cola **`std::queue<int>` (FIFO)**. Encola `start` (`discovered[start] = true`), y en cada iteración extrae el frente (`q.front()`, `q.pop()`), lo marca `processed[v] = true` y encola sus vecinos no descubiertos asignando `parent[y] = v`.
- **Propiedad clave (`9.3.3`):** Al explorar estrictamente por niveles de distancia creciente (`dist_nivel[]`), `parent[]` garantiza el **camino con menor número de arcos** en grafos no ponderados, reconstruido mediante la función recursiva `find_path(start, end, parent)`.
- **Grafo de prueba didáctico (`V = 10`, `E = 12` arcos no dirigidos):**
  - Arcos: `(1,2), (1,3), (1,4), (2,3), (2,5), (3,6), (4,7), (5,6), (5,8), (7,10), (8,9), (9,10)`.
  - Niveles resultantes desde `1`: Nivel 0 `{1}`, Nivel 1 `{2, 3, 4}`, Nivel 2 `{5, 6, 7}`, Nivel 3 `{8, 10}`, Nivel 4 `{9}`.
  - Arcos transversales evaluados sin reencolar ni sobreescribir `parent[]`: `(2, 3)`, `(5, 6)` y `(10, 9)`.
  - Tabla final de padres (`1..10`): `[-1, 1, 1, 1, 2, 3, 4, 5, 8, 7]`.
  - Camino mínimo verificado con `find_path(1, 10, parent)`: **`1 4 7 10`** (`3` arcos, evitando el desvío largo `1 → 2 → 5 → 8 → 9 → 10` de `5` arcos). Camino mínimo a `9`: **`1 2 5 8 9`** (`4` arcos).

#### B. Búsqueda en Profundidad — DFS ([`dfs.cpp`](dfs.cpp))
- **Mecanismo:** Implementado recursivamente (la pila de llamadas actúa como estructura **LIFO**). Marca `discovered[v] = true` al entrar, profundiza inmediatamente por el primer vecino no descubierto (`parent[y] = v; dfs(g, y)`) hasta llegar a nodos sin salida (*backtracking*), y recién marca `processed[v] = true` al regresar de todas sus llamadas hijas.
- **Detección de ciclos (`9.4.1`):** En un grafo no dirigido, cuando desde `x` se inspecciona un vecino `y` ya descubierto y todavía no procesado (`!processed[y]`, es decir, ancestro activo en la pila), si `parent[x] != y` entonces `(x, y)` es un **arco hacia atrás (*back edge*)**, confirmando un ciclo reconstruible con `find_path(y, x, parent)`. La bandera global `finished` permite detener la búsqueda al primer ciclo si se desea.
- **Componentes conexas / Islas (`9.4.2`):** `connected_components(Graph* g)` recorre `i = 1..nvertices` y lanza `dfs(g, i)` cada vez que `discovered[i] == false`, encontrando todas las piezas maximales desconectadas.
- **Grafo de prueba didáctico (`V = 10`, `E = 8` arcos no dirigidos en 3 islas):**
  - **Isla 1 (`1..6`):** arcos `(1,2), (2,4), (4,5), (2,3), (3,6), (6,1)`. Recorre `1 → 2 → 4 → 5` (callejón sin salida, *backtrack* `5 → 4 → 2`), sigue por `3 → 6` y detecta el ciclo **`1 2 3 6`** en el arco hacia atrás `(6, 1)`.
  - **Isla 2 (`7..9`):** arcos `(7,8), (7,9)`. Árbol sin ciclos.
  - **Isla 3 (`10`):** vértice aislado sin arcos.
  - Tabla final de padres (`1..10`): `[-1, 1, 2, 2, 4, 3, -1, 7, 7, -1]` (los tres `-1` corresponden a las raíces `1`, `7` y `10` de cada isla).

---

### 3.3 · Análisis de complejidad teórica y experimental

#### Complejidad teórica (con Lista de Adyacencias)
- **Tiempo — `O(V + E)`** tanto en BFS como en DFS (incluido `connected_components`):
  - Inicialización de `discovered`, `processed` y `parent`: `O(V)`.
  - Cada vértice entra una única vez en la cola o en `dfs()` gracias a `discovered[y]`: `O(V)`.
  - La suma de iteraciones sobre `g->degree[v]` recorre cada arco por sus dos extremos (`2E` en no dirigidos, `E` en dirigidos): `O(E)`.
  - Total: `O(V + E)`. *(Con matriz de adyacencia `V × V`, inspeccionar la fila completa por vértice subiría a `O(V²)`)*.
- **Espacio auxiliar — `O(V)`** para los arreglos de estado más la cola `q` en BFS (peor caso en grafos anchos) o la pila de recursión en DFS (peor caso en grafos lineales profundos).
- **Detección de ciclos con parada temprana (`finished = true`):** mejor caso `Ω(1)`, peor caso `O(V + E)` (si el grafo es acíclico).

#### Metodología de los experimentos en C++
- **Archivos ejecutados:** [`bfs_complejidad.cpp`](bfs_complejidad.cpp) y [`dfs_complejidad.cpp`](dfs_complejidad.cpp).
- **Compilación:** `g++ -O2 -std=c++11`.
- **Generación de grafos:** generador determinista LCG (`SimpleRNG`) que crea grafos simples no dirigidos (sin lazos ni multiarcos) con árbol generador aleatorio base cuando `E >= V - 1`.
- **Medición de tiempo y operaciones:** temporizador de alta resolución `QueryPerformanceCounter` en Windows (fallback a `std::chrono::high_resolution_clock`), calentamiento previo de caché, promedio de **`200` repeticiones** en Lista de Adyacencia y **`10` repeticiones** en Matriz de Adyacencia.

#### Experimento Principal (usado en las gráficas de la presentación): Escalando `V` con `E = 3V`

| V | E (`3V`) | Ops Lista (`V + 2E`) | BFS Lista (`µs`) | BFS Lista (`ms`) | DFS Lista (`µs`) | DFS Lista (`ms`) |
|---:|---:|---:|---:|---:|---:|---:|
| 250 | 750 | 1,750 | 6.9 µs | 0.0069 | 4.7 µs | 0.0047 |
| 500 | 1,500 | 3,500 | 11.2 µs | 0.0112 | 6.6 µs | 0.0066 |
| 1,000 | 3,000 | 7,000 | 11.5 µs | 0.0115 | 13.1 µs | 0.0131 |
| 1,500 | 4,500 | 10,500 | 17.2 µs | 0.0172 | 19.7 µs | 0.0197 |
| 2,000 | 6,000 | 14,000 | 24.3 µs | 0.0243 | 26.9 µs | 0.0269 |
| 3,000 | 9,000 | 21,000 | 51.9 µs | 0.0519 | 41.5 µs | 0.0415 |
| 4,000 | 12,000 | 28,000 | 49.2 µs | 0.0492 | 57.2 µs | 0.0572 |
| 5,000 | 15,000 | 35,000 | 68.4 µs | 0.0684 | 83.6 µs | 0.0836 |

#### Anexo de datos adicionales (por si el informe escrito incluye comparativa con Matriz `O(V²)` y variación de `E`)

**1) Comparativa Lista `O(V + E)` vs. Matriz `O(V²)` (`E = 3V`):**

| V | E | Ops Matriz (`V + V²`) | BFS Matriz (`ms`) | Speedup BFS | DFS Matriz (`ms`) | Speedup DFS |
|---:|---:|---:|---:|---:|---:|---:|
| 250 | 750 | 62,750 | 0.0829 | 12.00× | 0.0587 | 12.43× |
| 500 | 1,500 | 250,500 | 0.3064 | 27.43× | 0.1778 | 26.77× |
| 1,000 | 3,000 | 1,001,000 | 0.9665 | 83.78× | 0.7392 | 56.63× |
| 1,500 | 4,500 | 2,251,500 | 2.2399 | 130.13× | 1.5115 | 76.78× |
| 2,000 | 6,000 | 4,002,000 | 3.6665 | 150.83× | 2.6286 | 97.55× |
| 3,000 | 9,000 | 9,003,000 | 8.0454 | 155.10× | 6.2042 | 149.64× |
| 4,000 | 12,000 | 16,004,000 | 14.9181 | 303.32× | 12.3124 | 215.37× |
| 5,000 | 15,000 | 25,005,000 | 21.2601 | 311.01× | 18.7343 | 223.97× |

**2) Variando `E` con `V = 1,000` fijo (de grafo disperso a denso):**

| V | E | Ops Lista | BFS Lista (`ms`) | BFS Matriz (`ms`) | DFS Lista (`ms`) | DFS Matriz (`ms`) |
|---:|---:|---:|---:|---:|---:|---:|
| 1,000 | 1,000 | 3,000 | 0.0111 | 0.7698 | 0.0121 | 0.6947 |
| 1,000 | 25,000 | 51,000 | 0.0565 | 1.1220 | 0.0576 | 1.0350 |
| 1,000 | 100,000 | 201,000 | 0.2274 | 0.8857 | 0.2359 | 0.7073 |
| 1,000 | 250,000 | 501,000 | 0.5486 | 0.8857 | 0.6110 | 0.8054 |
| 1,000 | 450,000 | 901,000 | 0.8910 | 0.8838 | 0.8958 | 0.8560 |

---

## 4 · Cómo compilar y ejecutar localmente

### Programas didácticos (ejemplo de 10 nodos)
```powershell
g++ bfs.cpp -o bfs.exe
.\bfs.exe

g++ dfs.cpp -o dfs.exe
.\dfs.exe
```

### Programas de benchmark por consola (ingresar pares `V E`, termina con `0 0`)
```powershell
g++ -O2 -std=c++11 bfs_complejidad.cpp -o bfs_complejidad.exe
.\bfs_complejidad.exe

g++ -O2 -std=c++11 dfs_complejidad.cpp -o dfs_complejidad.exe
.\dfs_complejidad.exe
```

### Presentación interactiva
Abrir directamente [`backtracking_y_podas_de_optimizaci_n_presentaci_n_interactiva (1).html`](backtracking_y_podas_de_optimizaci_n_presentaci_n_interactiva%20%281%29.html) en cualquier navegador moderno (Chrome, Edge o Firefox). Navegación con flechas `←` / `→` o barra espaciadora.

# Guion Completo de Exposición (Láminas 01 a 17)

Guion sugerido para los **6 expositores**, alineado exactamente con las 17 láminas de [backtracking_y_podas_de_optimizaci_n_presentaci_n_interactiva (1).html](file:///c:/Users/Jeferson/Desktop/PC4Algoritmia/backtracking_y_podas_de_optimizaci_n_presentaci_n_interactiva%20(1).html).

> **Controles rápidos durante la expo:** cambia de lámina con las flechas `←` / `→` o los botones de abajo a la derecha.

---

## Apertura (Común) · Láminas 01 y 02

### Lámina 01 · Portada *(quien abre la expo)*
> *"Buenos días/tardes profesor y compañeros. Hoy el Grupo 2 presenta los dos algoritmos fundamentales de recorrido en grafos: **Búsqueda en Anchura (BFS)** y **Búsqueda en Profundidad (DFS)**, siguiendo el enfoque modular del libro de Skiena y Revilla llevado a C++."*

### Lámina 02 · Hoja de Ruta y Base Común *(30 seg)*
> *"Nuestra exposición se divide en 6 bloques: primero veremos la explicación conceptual, implementación en C++ y complejidad de BFS, y luego lo mismo para DFS.  
> Como base común en el código, representamos el grafo con listas de adyacencia (`struct Graph` con los arreglos `edges` y `degree`), y manejamos 3 estados para todo vértice: **no descubierto**, **descubierto** y **procesado**."*

---

## Bloque 1 · Explicación BFS · Láminas 03 y 04 *(Percy)*

### Lámina 03 · ¿Cómo piensa BFS?
> *"BFS significa Búsqueda en Anchura. Su idea es explorar el grafo **por capas o niveles de distancia** desde un nodo inicial: primero todos los vecinos a distancia 1, luego los de distancia 2, después los de distancia 3, igual que ondas en el agua.*
>
> *Para respetar ese orden estricto, BFS usa una **Cola (FIFO)**: el primero en llegar es el primero en atenderse. Además usa tres arreglos clave:*
> - *`discovered[]`: marca el nodo apenas entra a la cola, evitando visitarlo dos veces.*
> - *`processed[]`: lo marca cuando ya revisamos todos sus vecinos.*
> - *`parent[]`: guarda quién descubrió a quién, formando el árbol de recorrido.*
>
> *(Señala el diagrama de la derecha)* *En nuestro ejemplo de 10 nodos, parte en el Nivel 0 (nodo `1`), luego expande el Nivel 1 (`2, 3, 4`), Nivel 2 (`5, 6, 7`), Nivel 3 (`8, 10`) y finalmente Nivel 4 (`9`). Las líneas punteadas muestran conexiones entre nodos que ya habían sido descubiertos, por lo que no se reencolan."*

### Lámina 04 · Camino más corto sin pesos
> *"La gran propiedad de BFS es que **garantiza el camino más corto en grafos NO ponderados** (es decir, con la menor cantidad de arcos). ¿Por qué? Porque todos los nodos de distancia `d` entran a la cola antes que los de distancia `d + 1`, y el primer padre `parent[y]` asignado nunca se sobrescribe.*
>
> *(Señala el ejemplo de la derecha)* *Para ir del nodo `1` al `10`, existe un desvío largo de 5 arcos (`1→2→5→8→9→10`), pero BFS descubre el `10` primero por el atajo (`1→4→7→10`) de solo **3 arcos**. Luego, leyendo `parent[]` hacia atrás (`10→7→4→1`), la función `find_path` reconstruye esa ruta mínima."*

---

## Bloque 2 · Algoritmo BFS · Láminas 05, 06 y 07 *(Jean Paul)*

### Lámina 05 · Anatomía de `bfs()`
> *"Aquí vemos el algoritmo exacto del libro pasado a C++. En vez de una cola manual en C, usamos `std::queue<int>`: `q.push(start)` mete la raíz y la marca `discovered[start] = true`.*
>
> *Dentro del `while`, `q.front()` lee el nodo más antiguo y `q.pop()` lo retira. Lo marcamos `processed[v] = true` **antes** del `for` de vecinos; así, en grafos no dirigidos, cuando luego revisemos el arco en sentido contrario, `processed[y]` ya será verdadero y `process_edge` no se repite. Al usar las funciones gancho `valid_edge`, `process_vertex` y `process_edge`, podemos adaptar BFS a cualquier problema sin tocar el bucle principal."*

### Lámina 06 · Código completo `bfs.cpp`
> *"Este es el archivo `bfs.cpp` completo compilable en C++ con el grafo de ejemplo de 10 vértices y 12 arcos, junto con `initialize_graph`, `insert_edge`, `initialize_search` y `find_path`. (Pueden copiarlo directo con el botón de arriba)."*

### Lámina 07 · Simulador Interactivo BFS *(demostración en vivo)*
**Qué hacer en pantalla paso a paso:**
1. Presiona **`Solo Árbol Formándose`** y luego **`Paso ►`** unas 4–5 veces para mostrar cómo los nodos y sus líneas verdes aparecen capa por capa mientras la **Cola FIFO** se llena y vacía, y cómo la tabla `parent[]` / `nivel[]` se va actualizando en amarillo.
2. Cambia a **`Grafo Completo`** y presiona **`Auto ►►`** (o termina con **`Ruta Mínima 1 → 10`**) para mostrar los arcos transversales punteados (`2—3`, `5—6`, `10—9`) que NO cambian `parent[]`, y cómo al hacer clic en cualquier nodo (ej. el `10`) se ilumina el camino mínimo `1→4→7→10` (`3 arcos`).

---

## Bloque 3 · Complejidad BFS · Láminas 08 y 09 *(Luis)*

### Lámina 08 · Teoría `O(V + E)` y `O(V)`
> *"En grafos medimos la entrada con dos variables: `V` vértices y `E` arcos. Al ver un `for` dentro del `while`, alguien podría pensar que se multiplican y dan `O(V · E)`, pero no es así: primero limpiamos los arreglos en `O(V)`; luego, gracias a `discovered[]`, cada vértice entra a la cola una sola vez (`O(V)`); y el `for` interno solo recorre los vecinos reales de cada nodo, revisando cada arco por sus dos extremos (`2E`, o sea `O(E)`).*
>
> *En nuestro ejemplo de 10 nodos y 12 arcos, en vez de `10 × 12 = 120`, hace `10 + 24 = 34` pasos: por eso es **`O(V + E)`** (con una matriz subiría a `O(V²)`). En espacio ocupa **`O(V)`** por los arreglos y la cola, cuyo pico ocurre en grafos muy anchos."*

### Lámina 09 · Resultados Reales y Gráfica BFS
> *"Probamos `bfs_complejidad.cpp` en C++ escalando de `250` a `5,000` vértices con `E = 3V` y promediando `200` corridas. En la tabla vemos que con `250` nodos tarda `6.9 µs` y con `5,000` nodos (×20 más grande) tarda `68.4 µs`, dibujando una recta lineal que confirma `O(V + E)`.*
>
> *(Haz clic en **`Ops (V+2E)`**)* *Y si cambiamos al conteo exacto de operaciones, vemos la recta matemática perfecta desde `1,750` hasta `35,000` pasos."*

---

## Bloque 4 · Explicación DFS · Láminas 10 y 11 *(Manuel)*

### Lámina 10 · ¿Cómo piensa DFS?
> *"DFS significa Búsqueda en Profundidad. Como dice el libro, podemos pensarlo como un BFS pero usando una **Pila (LIFO)** en vez de una cola; al programarse recursivamente, la propia pila de llamadas del programa hace ese trabajo.*
>
> *En lugar de abrir todos los vecinos primero, DFS elige un camino y **avanza todo lo profundo posible** hasta chocar con un callejón sin salida. Recién ahí marca `processed[v] = true` y **retrocede (backtracking)** para probar la rama que dejó pendiente.*
>
> *(Señala el dibujo)* *Aquí en la Isla 1 avanza `1 → 2 → 4 → 5`, choca sin salida en `5`, retrocede hasta `2`, baja por `3 → 6` y detecta que `6` vuelve a `1`."*

### Lámina 11 · Aplicaciones estrella: Ciclos e Islas
> *"Esa forma de explorar le da a DFS dos superpoderes del libro:*
> 1. ***Detección de ciclos:** en un grafo no dirigido, todo nodo marcado `discovered` pero todavía `processed == false` sigue activo arriba en la pila. Si desde `x` vemos a un vecino `y` así, y **no es nuestro padre directo (`parent[x] != y`)**, es un **arco hacia atrás**: acabamos de cerrar un ciclo.*
> 2. ***Detección de islas (componentes conexas):** una isla es un conjunto **maximal** de nodos conectados entre sí. Un solo `dfs(1)` se queda atrapado en la primera isla; por eso `connected_components` recorre todos los vértices del `1` al `V` con un `for` externo y lanza un nuevo DFS cada vez que encuentra un nodo aún sin descubrir. Cada `-1` en `parent[]` marca la raíz de una isla distinta."*

---

## Bloque 5 · Algoritmo DFS · Láminas 12, 13 y 14 *(Jeferson)*

### Lámina 12 · Anatomía de `dfs()`, ciclos e islas
> *"Aquí tenemos `dfs()` del libro: marca `discovered[v] = true` al entrar, y si un vecino `y` es nuevo guarda `parent[y] = v` y se llama recursivamente. Recién al terminar el `for` marca `processed[v] = true`.*
>
> *Cuando entra al `else if (!processed[y])` llama a `process_edge(v, y)`: si `parent[x] != y`, detectó un arco hacia atrás e imprime el ciclo usando `find_path(y, x, parent)`. La bandera `finished` permite cortar al hallar el primer ciclo, o dejarla comentada como aquí para recorrer todas las islas en `connected_components()`."*

### Lámina 13 · Código completo `dfs.cpp`
> *"Este es el archivo `dfs.cpp` con nuestro grafo de ejemplo de 10 vértices dividido en **3 islas**: la Isla 1 (`1..6`) con rama sin salida y ciclo, la Isla 2 (`7..9`) en árbol sin ciclos, y el nodo aislado `10`."*

### Lámina 14 · Simulador Interactivo DFS *(demostración en vivo)*
**Qué hacer en pantalla paso a paso:**
1. En **`Grafo dfs.cpp (3 Islas + Ciclo)`**, pulsa **`Paso ►`** o **`Auto ►►`**:
   - Señala la **Pila de Recursión (LIFO)** subiendo a `1→2→4→5` y luego encogiéndose al hacer *backtrack* en `5`.
   - Señala cuando aparece el **arco rojo punteado `(6, 1)`** (`Ciclos = 1`) y cómo luego el bucle externo salta a la **Isla 2** (`7, 8, 9`) y a la **Isla 3** (`10`), dejando tres `-1` en `parent[]` (`1`, `7` y `10`).
2. *(Plus rápido)* Haz clic en **`Mismo de bfs.cpp (Comparar)`** y pulsa **`Auto ►►`** (o salta unos pasos) para que vean cómo en el mismo grafo donde BFS hallaba el `10` en 3 pasos, DFS da toda la vuelta profunda por `1→2→3→6→5→8→9→10` y detecta varios ciclos.

---

## Bloque 6 · Complejidad DFS y Cierre · Láminas 15, 16 y 17 *(John)*

### Lámina 15 · Teoría `O(V + E)` de DFS
> *"DFS tiene exactamente la misma complejidad temporal **`O(V + E)`**: cada vértice entra una sola vez a `dfs()` gracias a `discovered[]`, y en total solo revisa cada arco por sus dos extremos (`2E`).*
>
> *Un mito común es pensar que buscar islas con `connected_components` cuesta `O(V²)`: es falso, porque el `for` externo salta en `O(1)` los nodos ya descubiertos, así que sigue siendo **`O(V + E)`**. En detección de ciclos con parada temprana (`finished = true`), el mejor caso es `Ω(1)` y el peor `O(V + E)` si no hay ciclos. En memoria usa **`O(V)`** en la pila de recursión según la profundidad máxima."*

### Lámina 16 · Resultados Reales, Gráfica y Comparativa Final
> *"En nuestras pruebas con `dfs_complejidad.cpp` (`E = 3V`), el tiempo sube en línea recta desde `4.7 µs` en `250` nodos hasta `83.6 µs` en `5,000` nodos *(puedes pulsar **`Ops (V+2E)`** para mostrar la recta de operaciones)*.  
> En la mini tabla final vemos que ambos empatan en tiempo `O(V + E)` y espacio `O(V)`; la elección depende del problema: BFS para camino mínimo sin pesos y DFS para ciclos e islas."*

### Lámina 17 · Cierre *(30 seg)*
> *"En conclusión, **elige BFS** cuando busques distancias mínimas en grafos sin pesos o soluciones cercanas a la raíz; y **elige DFS** cuando necesites explorar ramas completas, detectar ciclos o contar componentes conexas. Muchas gracias, quedamos atentos a sus preguntas."*

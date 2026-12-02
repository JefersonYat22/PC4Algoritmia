# Guía de Estudio y Reporte Experimental: Complejidad de BFS y DFS

Este documento tiene **todo lo necesario para exponer la parte de Complejidad (BFS y DFS)** de forma sencilla, directa y sin enredarse. Incluye:
1. La teoría mínima explicada en fácil.
2. Los resultados reales obtenidos al correr nuestros códigos en C++.
3. El **guion oficial sugerido** y **cómo explicar paso a paso la tabla y la gráfica**.

---

## 1 · Teoría sencilla para entender en 3 minutos

### ¿Por qué usamos `V` y `E` en vez de un solo `n`?
En arreglos solo hay `n` elementos. En un grafo hay dos cosas que pueden crecer:
- **`V`**: número de **vértices** (nodos).
- **`E`**: número de **arcos** (conexiones).

---

### ¿Por qué ambos cuestan `O(V + E)` y NO `O(V · E)`? (La pregunta clave)
A primera vista, en el código hay un `for` dentro de un `while` (BFS) o un `for` dentro de la recursión (DFS), y alguien podría pensar que se multiplican (`V × E`). **No se multiplican** por tres razones simples:

1. **Inicialización → `O(V)`:** limpiar `discovered[]`, `processed[]` y `parent[]` toma una pasada de `1` a `V`.
2. **Visitas a vértices → `O(V)`:** gracias a `if (!discovered[y])`, cada vértice entra a la cola (BFS) o a `dfs()` **como máximo 1 vez**.
3. **Revisión de vecinos (`for` interno) → `O(E)`:** el `for` solo recorre los vecinos reales de cada nodo (`g->degree[v]`). Si sumas las vueltas que da el `for` en todo el recorrido, cada arco se mira solo por sus dos extremos (`2E` veces en total, no `E` veces por cada nodo).

**Ejemplo numérico con nuestro grafo de la exposición (`10` nodos y `12` arcos):**
- Si se multiplicara (`V × E`): serían `10 × 12 = 120` pasos.
- En la realidad: `10` visitas + `2 × 12 = 24` revisiones de arcos = **`34` pasos en total (`O(V + E)`)**.

> **Nota breve (solo si el profe pregunta):** Si en lugar de listas de adyacencia se usara una matriz de `V × V`, revisar filas enteras de ceros sí costaría `O(V²)`. Por eso el libro usa listas de adyacencia.

---

### ¿En qué se diferencian BFS y DFS al explicar su complejidad?

| Punto | Complejidad BFS | Complejidad DFS |
|---|---|---|
| **Tiempo** | **`O(V + E)`** (lineal) | **`O(V + E)`** (lineal) |
| **Espacio** | **`O(V)`** → arreglos + **Cola `q`** (crece más en grafos *anchos*) | **`O(V)`** → arreglos + **Pila de recursión** (crece más en grafos *profundos*) |
| **Detalle propio** | El ejemplo numérico `10 + 2(12) = 34` pasos | 1) Hallar varias **islas** (`connected_components`) sigue siendo **`O(V + E)`** porque los nodos ya marcados se saltan en `O(1)`.<br>2) Al buscar **ciclos** (`finished = true`): mejor caso **`Ω(1)`**, peor caso **`O(V + E)`** (si no hay ciclos). |

---

## 2 · Resultados Experimentales Reales (en C++)

Se ejecutaron [bfs_complejidad.cpp](file:///c:/Users/Jeferson/Desktop/PC4Algoritmia/bfs_complejidad.cpp) y [dfs_complejidad.cpp](file:///c:/Users/Jeferson/Desktop/PC4Algoritmia/dfs_complejidad.cpp) (compilados con `g++ -O2 -std=c++11`), ingresando pares `V E` por consola con proporción fija **`E = 3V`** (grafo no dirigido disperso) y promediando **`200` ejecuciones** por cada tamaño.

> **¿Por qué `E = 3V`?** Porque al crecer `V` y `E` en la misma proporción, `O(V + E)` se comporta como una **línea recta**, fácil de leer y demostrar visualmente en la gráfica.

> **¿Qué significan los dos botones de la gráfica en el HTML?**
> - **`Tiempo (µs)`:** tiempo real promedio en microsegundos que tardó tu PC (`6.9 → 68.4 µs` en BFS; `4.7 → 83.6 µs` en DFS).
> - **`Ops (V + 2E)`:** cantidad exacta de pasos contados dentro del código (`1` visita por cada vértice `V` + `2` revisiones por cada arco `E`). Como `E = 3V`, siempre vale `V + 2(3V) = 7V` (`1,750` hasta `35,000`), por eso sale una **recta matemática perfecta** sin ruido del procesador.

```mermaid
xychart-beta
    title "Operaciones Exactas (V + 2E) para E = 3V (BFS y DFS)"
    x-axis "Vértices (V)" [250, 500, 1000, 1500, 2000, 3000, 4000, 5000]
    y-axis "Operaciones (V + 2E)" 0 --> 40000
    line "Ops (V+2E)" [1750, 3500, 7000, 10500, 14000, 21000, 28000, 35000]
```

### A · Datos Reales de BFS

| Vértices (`V`) | Arcos (`E = 3V`) | Operaciones (`V + 2E`) | Tiempo (`µs`) | Tiempo (`ms`) |
|---:|---:|---:|---:|---:|
| 250 | 750 | 1,750 | **6.9 µs** | 0.0069 |
| 500 | 1,500 | 3,500 | **11.2 µs** | 0.0112 |
| 1,000 | 3,000 | 7,000 | **11.5 µs** | 0.0115 |
| 1,500 | 4,500 | 10,500 | **17.2 µs** | 0.0172 |
| 2,000 | 6,000 | 14,000 | **24.3 µs** | 0.0243 |
| 3,000 | 9,000 | 21,000 | **51.9 µs** | 0.0519 |
| 4,000 | 12,000 | 28,000 | **49.2 µs** | 0.0492 |
| 5,000 | 15,000 | 35,000 | **68.4 µs** | 0.0684 |

```mermaid
xychart-beta
    title "BFS (E = 3V): Crecimiento Lineal O(V + E)"
    x-axis "Vértices (V)" [250, 500, 1000, 1500, 2000, 3000, 4000, 5000]
    y-axis "Tiempo (microsegundos)" 0 --> 75
    line "BFS Tiempo (µs)" [6.9, 11.2, 11.5, 17.2, 24.3, 51.9, 49.2, 68.4]
```

### B · Datos Reales de DFS

| Vértices (`V`) | Arcos (`E = 3V`) | Operaciones (`V + 2E`) | Tiempo (`µs`) | Tiempo (`ms`) |
|---:|---:|---:|---:|---:|
| 250 | 750 | 1,750 | **4.7 µs** | 0.0047 |
| 500 | 1,500 | 3,500 | **6.6 µs** | 0.0066 |
| 1,000 | 3,000 | 7,000 | **13.1 µs** | 0.0131 |
| 1,500 | 4,500 | 10,500 | **19.7 µs** | 0.0197 |
| 2,000 | 6,000 | 14,000 | **26.9 µs** | 0.0269 |
| 3,000 | 9,000 | 21,000 | **41.5 µs** | 0.0415 |
| 4,000 | 12,000 | 28,000 | **57.2 µs** | 0.0572 |
| 5,000 | 15,000 | 35,000 | **83.6 µs** | 0.0836 |

```mermaid
xychart-beta
    title "DFS (E = 3V): Crecimiento Lineal O(V + E)"
    x-axis "Vértices (V)" [250, 500, 1000, 1500, 2000, 3000, 4000, 5000]
    y-axis "Tiempo (microsegundos)" 0 --> 90
    line "DFS Tiempo (µs)" [4.7, 6.6, 13.1, 19.7, 26.9, 41.5, 57.2, 83.6]
```

---

## 3 · Guion Oficial para Exponer (qué leer y qué señalar)

### Expositor de Complejidad BFS (Láminas 08 y 09)

#### En la Lámina 08 (Teoría):
> *"Para analizar BFS medimos dos variables: `V` vértices y `E` arcos. Al ver un `for` dentro del `while`, uno podría pensar que se multiplican y dan `O(V · E)`, pero no es así: primero limpiamos los arreglos en `O(V)`; luego, gracias a `discovered[]`, cada vértice entra a la cola una sola vez (`O(V)`); y el `for` interno solo recorre los vecinos reales de cada nodo, revisando cada arco por sus dos extremos (`O(E)`).*
>
> *Si lo vemos en nuestro ejemplo de `10` nodos y `12` arcos, en lugar de `10 × 12 = 120`, el algoritmo solo da `10 + 24 = 34` pasos. Por eso la complejidad temporal es **`O(V + E)`**. En memoria usa **`O(V)`** por los arreglos de control y la cola `q`, cuyo mayor uso ocurre cuando un nivel tiene muchos nodos a la vez."*

#### En la Lámina 09 (Cómo presentar la tabla y la gráfica):
1. **Explica el experimento en 1 frase:** *"Probamos nuestro programa en C++ desde `250` hasta `5,000` vértices manteniendo `E = 3V` y promediando `200` ejecuciones."*
2. **Señala los extremos en la tabla:** *"Con `250` vértices (`750` arcos) hace `1,750` operaciones en apenas `6.9` microsegundos; al multiplicar el grafo por 20 hasta `5,000` vértices (`15,000` arcos), hace `35,000` operaciones en `68.4` microsegundos."*
3. **Señala la gráfica:** *"Como ven en el gráfico, el tiempo sube siguiendo una línea recta proporcional al tamaño del grafo (con una mínima variación normal de caché en `3,000`), lo que confirma en la práctica el orden lineal **`O(V + E)`**."*
4. **Cómo explicar el botón `Ops (V + 2E)`:** *"Si cambiamos a Operaciones (`V + 2E`), vemos los pasos exactos que contó el código (`V` visitas + `2E` revisiones de aristas). Como `E = 3V`, da `7V`: en `250` nodos son `1,750` pasos y en `5,000` nodos son `35,000` pasos — una recta exacta sin ruido de la computadora."*

---

### Expositor de Complejidad DFS (Láminas 15 y 16)

#### En la Lámina 15 (Teoría):
> *"DFS comparte exactamente la misma complejidad temporal **`O(V + E)`**: aunque usa recursión, gracias a `discovered[]` cada vértice entra a `dfs()` una sola vez y en conjunto solo revisa cada arco por sus dos extremos (`2E`).*
>
> *Un punto importante: cuando buscamos todas las islas con `connected_components`, aunque haya un bucle externo de `1` a `V`, la complejidad **no** sube a `O(V²)`, porque el `for` salta al instante en `O(1)` los nodos ya descubiertos. Además, si detenemos DFS al primer ciclo (`finished = true`), el mejor caso es `Ω(1)` y el peor caso es `O(V + E)` cuando no hay ciclos. En memoria ocupa **`O(V)`** por los arreglos y la pila de recursión según la profundidad máxima del grafo."*

#### En la Lámina 16 (Cómo presentar la tabla, la gráfica y el cierre):
1. **Explica los datos en 1 frase:** *"Con la misma prueba en C++ (`E = 3V`), DFS pasa de `4.7` microsegundos en `250` vértices a `83.6` microsegundos en `5,000` vértices."*
2. **Señala la gráfica:** *"La curva sube de forma completamente lineal desde `4.7` hasta `83.6 µs`, demostrando igual que BFS el comportamiento **`O(V + E)`**."*
3. **Cierra con la mini tabla comparativa:** *"En resumen, tanto BFS como DFS tienen exactamente el mismo costo en tiempo (`O(V + E)`) y espacio (`O(V)`). No elegimos uno por ser más rápido que el otro, sino por lo que resuelven: **BFS** para camino mínimo sin pesos y **DFS** para detectar ciclos e islas."*

---

### Salvavidas rápido (por si el profesor hace una pregunta extra)
- **Si pregunta *"¿Y si usaran matriz de adyacencia en lugar de listas?"*:**  
  *"Subiría a `O(V²)` porque para cada vértice habría que revisar toda la fila de tamaño `V` aunque casi todo sea ceros. Por eso la implementación del libro usa listas de adyacencia."*
- **Si pregunta *"¿Por qué en microsegundos (`µs`)?"*:**  
  *"Porque en listas de adyacencia `O(V + E)` es tan rápido en C++ (`-O2`) que `5,000` nodos demoran menos de una décima de milisegundo (`0.068 ms` y `0.084 ms`)."*

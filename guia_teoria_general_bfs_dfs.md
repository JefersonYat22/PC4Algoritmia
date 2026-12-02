# Guía Conceptual Simple: Explicación General de BFS y DFS (Sin Código)

Esta guía está hecha especialmente para los compañeros encargados de la **Explicación General de BFS (Láminas 03 y 04)** y **Explicación General de DFS (Láminas 10 y 11)**.  
No necesitas explicar sintaxis de C++ ni detalles de programación: solo entender **qué hace cada algoritmo, qué significan sus etiquetas y qué contar en cada lámina**.

---

## 0 · Idea básica que comparten ambos (para no confundirse)

Imagina un grafo como un **mapa de ciudades (vértices)** conectadas por **carreteras (arcos)**.  
Para no dar vueltas en círculo eternamente al recorrer el mapa, ambos algoritmos le ponen **3 etiquetas** a cada ciudad:

1. **No descubierto:** nadie ha pasado por aquí todavía.
2. **Descubierto (`discovered`):** ya vimos que esta ciudad existe y la anotamos como pendiente por revisar.
3. **Procesado (`processed`):** ya terminamos de revisar todas sus carreteras vecinas.

Además, ambos van llenando una libreta llamada **`parent` (padre)**: cada vez que llegamos por primera vez a una ciudad `Y` desde una ciudad `X`, anotamos *"el padre de Y es X"*. Eso dibuja un **árbol de rutas** sin ciclos desde el punto de partida.

---

## 1 · Explicación General de BFS (Láminas 03 y 04)

### ¿Qué es BFS en una oración?
**BFS (*Breadth-First Search* o Búsqueda en Anchura)** recorre el mapa **por capas o niveles de distancia**, como ondas que se expanden en el agua desde el punto de inicio.

### ¿Cómo decide a dónde ir primero? → La Cola (`FIFO`)
- Usa una **Cola**, exactamente como la fila del banco: **el primero en llegar es el primero en salir (FIFO)**.
- Cuando estás en el inicio (Nivel `0`), anotas a todos sus vecinos directos (Nivel `1`) al final de la cola.
- No pasas al Nivel `2` hasta que terminaste de atender a **todos** los del Nivel `1`.
- **Regla clave:** si miras una carretera que lleva a una ciudad que **ya estaba anotada (`discovered`)**, simplemente la ignoras y **no** la vuelves a meter a la cola ni cambias su `parent`.

### ¿Para qué sirve principalmente? → Camino más corto (sin pesos)
- Como BFS explora **primero** todo lo que está a 1 paso, luego a 2 pasos, luego a 3 pasos, **la primera vez que toca una ciudad garantiza que llegó por el camino con menos pasos posibles**.
- **Ojo (condición importante del libro):**
  1. Solo funciona en grafos **no ponderados** (cuando todas las carreteras "cuestan" lo mismo: 1 salto).
  2. El camino mínimo es siempre desde el **nodo inicial** donde arrancó el recorrido.

### Cómo explicar tus dos láminas en el HTML
- **En la Lámina 03 (Diagrama de ondas):**
  - Explica los 3 puntos de la izquierda (por niveles, regla de la cola FIFO, y que los 3 arreglos sirven solo para anotar si fue descubierto, procesado y quién es su padre).
  - Señala las bandas de colores del dibujo (`Nivel 0` → `1`; `Nivel 1` → `2, 3, 4`; `Nivel 2` → `5, 6, 7`; `Nivel 3` → `8, 10`; `Nivel 4` → `9`). Explica que las líneas punteadas son caminos que sobraban porque ese nodo ya estaba descubierto.
- **En la Lámina 04 (Atajo vs Desvío Largo):**
  - Señala el ejemplo para llegar al **`10`**: aunque hay una ruta larga de **5 saltos** (`1→2→5→8→9→10`), BFS encuentra primero la ruta de **3 saltos** (`1→4→7→10`).
  - Señala la tabla de abajo (`parent[]` y `nivel[]`): explica que `parent[]` funciona como migas de pan al revés (`10` viene de `7`, `7` viene de `4`, `4` viene de `1`), y `find_path` solo sigue esos padres para armar el camino corto.

---

## 2 · Explicación General de DFS (Láminas 10 y 11)

### ¿Qué es DFS en una oración?
**DFS (*Depth-First Search* o Búsqueda en Profundidad)** avanza por **un solo camino todo lo fondo que pueda** hasta chocar con un callejón sin salida, y recién ahí retrocede para probar otro camino.

### ¿Cómo decide a dónde ir? → La Pila (`LIFO`) y Backtracking
- Funciona como una **Pila** (o llamándose a sí mismo de forma recursiva): **lo último que abres es lo primero que terminas (LIFO)**.
- Imagina recorrer un laberinto: en cada cruce tomas el primer pasillo nuevo y sigues derecho; cuando chocas contra una pared, **retrocedes (*backtracking*)** al último cruce donde dejaste un pasillo pendiente y entras por ahí.
- **Diferencia visual clave frente a BFS:**
  - En BFS una ciudad se marca *procesada* apenas la atendemos para luego visitar a sus vecinos por capas.
  - En DFS una ciudad **no** se marca *procesada* hasta que terminamos de explorar **todo el camino que salía de ella**. Por eso, cualquier ciudad que siga *descubierta* pero *no procesada* significa que **seguimos parados encima de esa ruta** (es un ancestro activo).

### ¿Para qué sirve principalmente? → 2 Superpoderes del libro
1. **Detectar Ciclos (Lámina 11, izquierda):**
   - Mientras caminas por una ruta activa, si ves una puerta que conecta con una ciudad donde **todavía estás parado (ancestro activo)** —y no es simplemente la puerta por la que acabas de entrar (`parent`)— acabas de dar una vuelta cerrada: **¡encontraste un ciclo!** (a esa conexión se le llama **arco hacia atrás**).
2. **Detectar Islas / Componentes Conexas (Lámina 11, derecha):**
   - **¿Qué es una "isla" (componente conexa)?** Es un grupo completo de ciudades donde puedes ir de cualquiera a cualquiera (se dice **conjunto maximal**, o sea, toda la pieza entera unida, sin dejar partes conectadas afuera).
   - **¿Cómo salta de una isla a otra si no hay puentes?** El recorrido DFS por sí solo queda atrapado en una isla. Para encontrarlas todas, un **recorrido general** revisa la lista de ciudades del `1` al final: cada vez que encuentra una ciudad que nadie ha pisado todavía, suelta ahí un nuevo DFS para explorar toda esa nueva isla.
   - En la libreta `parent[]`, cada isla nueva empieza con `-1` (porque no tiene padre de otra isla).

### Cómo explicar tus dos láminas en el HTML
- **En la Lámina 10 (Traza de profundidad):**
  - Explica la diferencia con BFS: en vez de abrir por capas, se va hasta el fondo.
  - Señala el dibujo de la Isla 1 paso a paso: arranca en `1 → 2 → 4 → 5`, llega al callejón sin salida (`Sin salida ↺`), retrocede hasta `2`, toma el camino de abajo `3 → 6` y ve la línea punteada roja hacia `1` (`Ciclo!`).
- **En la Lámina 11 (Aplicaciones):**
  - Lado izquierdo: explica con tus palabras qué es un *arco del árbol* (camino normal) vs un *arco hacia atrás* (conecta con un ancestro que sigue abierto → ciclo).
  - Lado derecho: explica qué es una isla (conjunto maximal conectado) y la idea de revisar nodo por nodo para lanzar DFS en cada isla sin explorar.
  - Recuadro inferior: resume que el ejemplo de código de tu compañero une las dos cosas a la vez (encuentra las 3 islas y avisa cuál tiene ciclo).

# 8-Puzzle | Estructuras de Datos y Programación II

Proyecto final que integra las materias de **Estructuras de Datos II** y **Programación II**: un juego de 8-puzzle en **C++** con interfaz gráfica en **Qt6 (Widgets)**. Incluye un modo manual con sugerencias y un modo inteligente que resuelve el tablero con el algoritmo **A\***. Las estructuras de datos clave (lista enlazada, cola de prioridad/min-heap y arreglos dinámicos) están implementadas a mano, sin usar la STL.

## Características

- **Modo Manual:** el jugador desliza las fichas y puede pedir una pista calculada con A\* de profundidad acotada.
- **Modo Inteligente (A\*):** se configura un tablero inicial y uno meta, y el programa calcula la solución y la reproduce paso a paso.
- **Dos niveles de juego:**
  - Nivel 1: estándar, sin límite de tiempo (100 pts).
  - Nivel 2: desafío de 120 segundos (250 pts + bonus).
- **Tabla de puntuaciones:** guarda alias, puntos acumulados y fecha en `puntuaciones.txt`, ordenada de mayor a menor.
- **Tableros siempre resolubles:** la mezcla aleatoria se hace con movimientos válidos y existe verificación por paridad de inversiones.

## Estructuras de datos y algoritmos

| Componente | Descripción |
|---|---|
| `Tablero` | Matriz 3x3, movimiento de fichas, comparación (`==`, `!=`), distancia Manhattan y verificación de resolubilidad. |
| `NodoBusqueda` | Nodo del árbol de estados de A\* con `g`, `h`, `f` y puntero al padre. |
| `ListaNodos` | Lista enlazada simple para nodos visitados y manejo de memoria. |
| `ColaPrioridad` | Min-Heap propio con redimensionamiento dinámico, ordenado por menor `f(n)`. |
| `ModoJuego` | Clase base abstracta con `ModoManual` y `ModoInteligente` como clases derivadas (polimorfismo). |
| `GestorPuntuaciones` | Arreglo dinámico de registros con persistencia en archivo de texto. |
| `MainWindow` | Interfaz Qt con páginas: menú, tablero, configuración del modo inteligente y récords. |

**Heurística:** distancia de Manhattan, `f(n) = g(n) + h(n)`.

## Estructura del proyecto

```
Estructuras-y-Progra/
├── Puzzle8_ED2/            # Proyecto completo (versión final)
│   ├── CMakeLists.txt
│   ├── main.cpp
│   ├── MainWindow.h / .cpp
│   ├── Tablero.h / .cpp
│   ├── Estructuras.h / .cpp
│   ├── ModoJuego.h / .cpp
│   └── GestorPuntuaciones.h / .cpp
└── *.h / *.cpp             # Copias de la lógica del juego en la raíz
```

## Requisitos

- Compilador con soporte de **C++17** o superior
- **CMake 3.19+**
- **Qt 6.5+** (módulos `Core` y `Widgets`)

## Compilación y ejecución

```bash
git clone https://github.com/jacobesplop28-arch/Estructuras-y-Progra.git
cd Estructuras-y-Progra/Puzzle8_ED2

cmake -S . -B build
cmake --build build

./build/Puzzle8_ED2        # En Windows: build\Puzzle8_ED2.exe
```

Si CMake no encuentra Qt, indica su ubicación:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/ruta/a/Qt/6.x/gcc_64
```

También puedes abrir `Puzzle8_ED2/CMakeLists.txt` directamente en **Qt Creator** o **CLion**.

## Cómo jugar

1. Escribe tu **alias** en el menú y elige el **nivel**.
2. Pulsa **Modo Manual** para jugar, o **Modo Inteligente (A\*)** para que el programa resuelva un tablero que tú configures.
3. En modo manual, haz clic en una ficha adyacente al espacio vacío para moverla, o usa **Sugerir Jugada (A\*)** para ver el siguiente mejor movimiento.
4. Consulta tus puntos en **Tabla de Puntuaciones**.

## Autor

**Jacob Esparza López** — Ingeniería en Sistemas Computacionales
Universidad Autónoma de Aguascalientes (UAA)

## Licencia

Proyecto académico desarrollado para las materias de Estructuras de Datos II y Programación II (UAA).

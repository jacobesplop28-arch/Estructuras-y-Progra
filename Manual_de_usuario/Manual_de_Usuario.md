# Manual de Usuario — 8-Puzzle Solver & Game

**Proyecto:** Puzzle8_ED2 — Estructuras de Datos II y Programación II (UAA)
**Autor:** Jacob Esparza López

---

## 1. Introducción
**8-Puzzle Solver & Game** es un juego de rompecabezas deslizante de $3 \times 3$ con ocho fichas numeradas (`1` a `8`) y un espacio vacío. El objetivo es ordenar las fichas deslizándolas hacia el espacio vacío hasta alcanzar la configuración meta:

| | | |
|:-:|:-:|:-:|
| 1 | 2 | 3 |
| 4 | 5 | 6 |
| 7 | 8 | *(vacío)* |

El programa ofrece dos formas de uso:

- **Modo Manual:** tú juegas, con la opción de pedir ayuda al algoritmo $A^*$.
- **Modo Inteligente:** el programa resuelve por ti cualquier configuración que definas y te muestra la solución paso a paso.

---

## 2. Requisitos del Sistema
- **Sistema Operativo:** Windows 10/11 o Linux (Ubuntu 22.04 / 24.04).
- **Compilador y Herramientas:** Compilador C++17 (GCC/MinGW o MSVC), CMake 3.19+ y librerías Qt 6.5+ (`Core` y `Widgets`).

---

## 3. Instalación y Ejecución

### 3.1 Obtener el código
```bash
git clone https://github.com/jacobesplop28-arch/Estructuras-y-Progra.git
cd Estructuras-y-Progra/Puzzle8_ED2
```

### 3.2 Compilar
```bash
cmake -S . -B build
cmake --build build
```
Si CMake no encuentra Qt, indica su ubicación con `-DCMAKE_PREFIX_PATH=/ruta/a/Qt/6.x/<kit>`.

> **Alternativa:** abre `CMakeLists.txt` directamente en **Qt Creator** o **CLion**, selecciona un kit con Qt 6.5+ y presiona *Compilar y Ejecutar*.

**Dependencias en Ubuntu:**
```bash
sudo apt install build-essential cmake qt6-base-dev
```

### 3.3 Ejecutar
- **Linux:** `./build/Puzzle8_ED2`
- **Windows:** `build\Puzzle8_ED2.exe`

> **Importante:** el archivo `puntuaciones.txt` se crea y se lee en la carpeta desde la que se ejecuta el programa. Ejecútalo siempre desde la misma carpeta para conservar tu historial.

---

## 4. Pantalla Principal (Menú de Inicio)
Al ejecutar `Puzzle8_ED2`, se muestra el menú principal con las siguientes opciones:
1. **Jugador (Alias):** Campo de texto obligatorio para el Modo Manual (máximo 20 caracteres). Si se intenta iniciar sin escribir un alias, el sistema muestra una advertencia de validación ("Escribe tu alias antes de iniciar.").
2. **Nivel de Dificultad:**
   - **Nivel 1 (Estándar):** Partida sin límite de tiempo; otorga **100 puntos** al completarse.
   - **Nivel 2 (Desafío):** Contrarreloj de **120 segundos**; otorga **250 puntos base + 1 punto adicional por cada segundo restante**.
3. **Botones de Navegación:**
   - `Modo Manual`: Inicia una partida aleatoria resoluble en el nivel seleccionado.
   - `Modo Inteligente (A*)`: Abre la pantalla de configuración de estado inicial y estado meta.
   - `Tabla de Puntuaciones`: Muestra el historial acumulado de jugadores ordenado de mayor a menor puntaje.

<p align="center">
  <img src="img/menu_principal.png" alt="Menú principal" width="420"><br>
  <em>Figura 1. Menú principal</em>
</p>

---

## 5. Cómo Jugar en Modo Manual
1. En la cuadrícula de $3 \times 3$, haz clic sobre cualquier ficha numerada del `1` al `8` que sea adyacente (arriba, abajo, izquierda o derecha) al espacio vacío oscuro. Las fichas no se mueven en diagonal ni si no están junto al espacio vacío.
2. Cada desplazamiento válido incrementa el contador de **Movimientos** en la esquina superior derecha. Los clics en fichas que no pueden moverse se ignoran y no cuentan.
3. **Sugerencia de Jugada (`Sugerir Jugada (A*)`):** Si necesitas ayuda, presiona este botón para que el algoritmo $A^*$ calcule la mejor jugada siguiente y resalte en **color naranja** la ficha que conviene mover. La sugerencia se calcula con una búsqueda de profundidad limitada, por lo que indica un buen siguiente paso, pero no siempre la ruta más corta hasta el final.
4. **Mezclar Nuevo:** Genera una nueva configuración inicial aleatoria garantizando que tenga solución. Reinicia el contador de movimientos y, en el Nivel 2, también el cronómetro a 120 s.
5. **Menu:** Regresa al menú principal. Si abandonas una partida en curso, **no se otorgan puntos**.
6. Al ordenar las piezas del `1` al `8` (con el espacio vacío en la esquina inferior derecha), aparece el mensaje "Ganaste en X movimientos" con los puntos obtenidos, el sistema registra automáticamente tu puntaje en `puntuaciones.txt` y regresa al menú.

### 5.1 Elementos de la pantalla de juego

| Elemento | Descripción |
|---|---|
| Etiqueta superior izquierda | Muestra tu alias y el nivel (por ejemplo, `Jacob (Nivel 2)`). |
| Etiqueta de tiempo | `Sin limite` en el Nivel 1; cuenta regresiva `Tiempo: Ns` en el Nivel 2. |
| Etiqueta de movimientos | `Movimientos: N` en modo manual. |
| Fichas azules | Fichas numeradas del tablero. |
| Casilla oscura | El espacio vacío. |
| Ficha naranja | Ficha sugerida por el algoritmo $A^*$ para el siguiente movimiento. |
| `Mezclar Nuevo` / `Sugerir Jugada (A*)` | Visibles solo en Modo Manual. |
| `Siguiente Paso` | Visible solo en Modo Inteligente. |
| `Menu` | Regresa al menú principal (visible siempre). |

### 5.2 Nivel 2: fin del tiempo
Si el cronómetro llega a 0 antes de resolver el tablero, aparece el aviso **"Tiempo agotado"**, la partida termina sin puntos y regresas al menú.

<p align="center">
  <img src="img/modo_manual.png" alt="Tablero en Modo Manual con sugerencia" width="420"><br>
  <em>Figura 2. Modo Manual: la ficha naranja es la jugada sugerida por A*</em>
</p>

---

## 6. Cómo Usar el Modo Inteligente ($A^*$)
1. Desde el menú principal, haz clic en **Modo Inteligente (A\*)**. En este modo **no es necesario escribir un alias** y no se otorgan puntos.
2. Utiliza las casillas numéricas (`0` a `8`) para definir el **Tablero Inicial** (izquierda) y el **Tablero Meta** (derecha). El valor `0` representa el espacio vacío y no deben repetirse números. Al abrir la pantalla ya aparece un ejemplo cargado que puedes modificar.
3. Presiona **Resolver Paso a Paso**:
   - El sistema valida que no haya números repetidos y verifica matemáticamente (mediante paridad de inversiones) que exista una solución posible hacia la meta.
   - Si existe solución, se abre el tablero y el programa reproduce automáticamente la secuencia óptima de movimientos cada 550 ms (también puedes avanzar manualmente con el botón `Siguiente Paso`).
   - El indicador `Paso: X / N` muestra el avance. Al llegar al último paso, la reproducción se detiene.
4. Presiona **Menu** para volver al inicio, o **Volver** en la pantalla de configuración para cancelar.

### 6.1 Mensajes de error posibles

| Mensaje | Causa | Solución |
|---|---|---|
| **Datos invalidos** | Repetiste algún número o falta alguno del `0` al `8`. | Usa cada número del `0` al `8` exactamente una vez en cada tablero. |
| **Sin solucion** | El tablero inicial y la meta tienen distinta paridad de inversiones, por lo que es imposible llegar de uno al otro. | Cambia el tablero inicial o la meta (por ejemplo, intercambia dos fichas distintas del vacío). |
| **No se encontro traza de solucion** | El algoritmo no halló una ruta hacia la meta. | Revisa los tableros y vuelve a intentar. |

<p align="center">
  <img src="img/config_inteligente.png" alt="Configuración del Modo Inteligente" width="420"><br>
  <em>Figura 3. Configuración de tablero inicial y meta</em>
</p>

<p align="center">
  <img src="img/modo_inteligente_resolviendo.png" alt="Resolución paso a paso" width="420"><br>
  <em>Figura 4. Resolución paso a paso (Paso 9 de 24)</em>
</p>

---

## 7. Tabla de Puntuaciones
Al pulsar **Tabla de Puntuaciones**, se despliega una tabla con tres columnas: **Alias**, **Puntos Acumulados** y **Última Fecha**. Si juegas varias partidas con el mismo alias, tus puntos se suman automáticamente y la tabla se reordena de mayor a menor.

- La fecha se guarda con formato `AAAA-MM-DD`.
- Los datos se almacenan en el archivo de texto `puntuaciones.txt` (un registro por línea con el formato `alias|puntos|fecha`).
- Si aún no hay partidas registradas, la tabla aparece vacía.
- Para reiniciar el ranking, cierra el programa y elimina `puntuaciones.txt`.
- Usa **Volver al Menu** para regresar.

<p align="center">
  <img src="img/tabla_puntuaciones.png" alt="Tabla de puntuaciones" width="520"><br>
  <em>Figura 5. Tabla de puntuaciones</em>
</p>

---

## 8. Resumen de Puntuación

| Nivel | Tiempo límite | Puntos base | Bonus | Ejemplo |
|---|---|---|---|---|
| Nivel 1 — Estándar | Ninguno | 100 | — | 100 pts |
| Nivel 2 — Desafío | 120 s | 250 | +1 por segundo restante | Resuelto con 45 s restantes → 295 pts |

---

## 9. Consejos para Jugar
- Resuelve primero la fila superior, luego la del medio, y deja la fila inferior para el final.
- En el Nivel 2 no pierdas tiempo; usa `Sugerir Jugada (A*)` si te atoras, aunque cada consulta consume segundos del reloj.
- Usa el Modo Inteligente para ver cómo resolvería el programa un tablero y aprender estrategias.

---

## 10. Solución de Problemas

| Problema | Posible solución |
|---|---|
| CMake no encuentra Qt | Define `CMAKE_PREFIX_PATH` apuntando a la carpeta del kit de Qt 6 instalado. |
| En Windows aparece error de DLL faltante al abrir el `.exe` | Ejecuta `windeployqt` sobre el ejecutable o inicia el programa desde Qt Creator. |
| El ranking aparece vacío después de reabrir el programa | Ejecuta el programa desde la misma carpeta donde se creó `puntuaciones.txt`. |
| No se puede iniciar una partida manual | Escribe un alias en el campo "Jugador". |
| Aparece "Sin solucion" en el Modo Inteligente | Los tableros tienen distinta paridad; modifica alguno de ellos. |

---

## 11. Preguntas Frecuentes
**¿Todos los tableros aleatorios tienen solución?**
Sí. Las configuraciones del Modo Manual se generan con movimientos válidos a partir del tablero resuelto, por lo que siempre son resolubles.

**¿Puedo usar una meta distinta a la clásica?**
Solo en el Modo Inteligente, siempre que ambos tableros tengan la misma paridad de inversiones.

**¿Gano puntos en el Modo Inteligente?**
No. Es un modo de demostración del algoritmo.

**¿Las sugerencias siempre son óptimas?**
No necesariamente. En el Modo Manual el algoritmo busca con profundidad limitada para responder rápido; el Modo Inteligente calcula la solución completa.

---

## 12. Glosario
- **A\* (A estrella):** algoritmo de búsqueda que expande primero el estado con menor costo estimado total $f(n) = g(n) + h(n)$, donde $g$ es el costo recorrido y $h$ la estimación hasta la meta.
- **Distancia Manhattan:** suma de las distancias horizontales y verticales de cada ficha a su posición meta; se usa como heurística $h(n)$.
- **Paridad de inversiones:** criterio matemático que determina si un tablero puede transformarse en otro mediante movimientos válidos.
- **Min-Heap (cola de prioridad):** estructura que entrega siempre el nodo con menor $f(n)$.

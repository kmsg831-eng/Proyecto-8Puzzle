# 8-Puzzle con A*

Proyecto final de **Estructuras de Datos II**, Ingeniería en Sistemas Computacionales, Universidad Autónoma de Aguascalientes.

**Integrantes:** Ivette Alejandra Elías Ruiz/Karla Michelle Salazar Gomez 
**Profesor:** Eduardo Serna-Pérez

Juego del 8-puzzle hecho en C++ con SFML 3. Incluye un modo manual y un modo con ayuda del algoritmo A* (distancia Manhattan), dos niveles de dificultad, vidas, tiempo, pausa y un historial de puntuaciones.

## Requisitos del sistema

- Windows 10 u 11
- Compilador C++17 (MinGW-w64 mediante MSYS2, UCRT64)
- CMake 3.21 o superior
- SFML 3 (en MSYS2: `pacman -S mingw-w64-ucrt-x86_64-sfml`)
- Ninja (opcional, es el generador que usa VS Code con CMake Tools)

## Estructura del proyecto

```
Proyecto/
├── CMakeLists.txt
├── main.cpp              pantallas, eventos, dibujo, puntuaciones y pausa
├── Grafo.hpp / .cpp      matriz de adyacencia 9x9
├── Estado.hpp / .cpp     tablero, sucesores, heurística, mezcla aleatoria
├── CreaNodo.hpp          nodo del árbol de búsqueda (g, h, f, padre)
├── algortmoA.hpp / .cpp  algoritmo A*
├── Boton.hpp             botón con texto
├── VT323/                fuente VT323-Regular.ttf
└── imagenes/             fondo.jpg
```

## Cómo compilar y ejecutar

Desde la carpeta del proyecto:

```
cmake -B build
cmake --build build
```

Después ejecuta `build/8Puzzle.exe`. CMake copia las carpetas `VT323` e `imagenes` junto al ejecutable, así que **ambas carpetas deben existir en la raíz del proyecto** antes de compilar.

Si usas VS Code con la extensión CMake Tools: *Delete Cache and Reconfigure*, luego *Build* y ejecuta.

Si Windows dice que falta una DLL de SFML, agrega `C:\msys64\ucrt64\bin` al PATH o ejecuta desde una terminal de MSYS2 UCRT64.

## Manual de usuario

### Inicio y menú

1. Al abrir el juego aparece el título. Haz clic o presiona cualquier tecla.
2. En el menú principal:
   - **Start:** elegir nivel y jugar.
   - **Puntuaciones:** ver las mejores 5 partidas.
   - **Salir:** cerrar el juego.

### Niveles

| | Fácil | Difícil |
|---|---|---|
| Fichas | Número y color | Solo color |
| Tiempo por tablero | 5 minutos | 3 minutos |

Al elegir nivel se muestra durante 6 segundos el orden correcto (la meta). Memorízalo: después empieza el tiempo.

### Cómo jugar

- **Mover una ficha:** haz clic sobre una ficha que esté junto al espacio vacío.
- El objetivo es dejar las fichas ordenadas del 1 al 8, con el espacio vacío al final.
- Arriba a la izquierda ves el nivel, los puntos, el tiempo y las vidas.

### Botones y teclas durante la partida

| Acción | Botón | Tecla |
|---|---|---|
| Sugerir un movimiento (resalta una ficha con borde amarillo) | Sugerencia | H |
| Nuevo tablero aleatorio | Nuevo | R |
| Resolver automáticamente con A*, paso a paso | Resolver | Espacio |
| Pausar / continuar | Pausa / Continuar | P o Esc |
| Volver al menú | Menu | — |

### Puntos, vidas y tiempo

- Resolver un tablero a mano suma **100 puntos más 1 por cada segundo que sobraba**.
- Usar la sugerencia **resta 10 puntos**.
- Resolver con el botón *Resolver* no suma puntos de victoria.
- Si se acaba el tiempo, pierdes **una vida** y se mezcla un tablero nuevo. Con 0 vidas termina la partida (*Game Over*).
- La pausa detiene el tiempo y oculta el tablero.

### Puntuaciones

Al terminar una partida se guarda el resultado en `puntuaciones.txt` (junto al ejecutable). El archivo conserva las 5 mejores, y se ven ordenadas de mayor a menor en **Puntuaciones**.

## Cómo funciona por dentro (resumen)

- El tablero es un `std::array<int, 9>` y el 0 es el espacio vacío.
- `Grafo` guarda la matriz de adyacencia 9×9 que dice qué casillas son vecinas.
- `Estado` genera los tableros sucesores, calcula la distancia Manhattan y revisa si un tablero tiene solución (paridad de inversiones).
- `Astrella` usa `priority_queue` como lista abierta, `map` para los mejores costos y `deque` para guardar los nodos y reconstruir el camino.
- Los tableros nuevos se generan con movimientos legales al azar desde la meta, así que siempre se pueden resolver.

## Créditos

- Fuente: VT323 (Google Fonts, licencia OFL).
- Librería gráfica: SFML 3.

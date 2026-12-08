#include <SFML/Graphics.hpp>
#include <iostream>
#include <array>
#include <algorithm>
#include <cmath>
#include <vector>      // para guardar el camino de la solucion
#include <optional>
#include "Grafo.hpp"   // matriz de adyacencia
#include "Estado.hpp" // clase Estado
#include "algortmoA.hpp"  //algoritmo A*

using namespace std;

int main() {
    sf::RenderWindow window(sf::VideoMode({900, 900}), "8-Puzzle");//dice cuanto de va a abrir la ventana
    window.setFramerateLimit(60);

    // Tablero inicial (0 representa el espacio vacio)
    std::array<int, 9> tablero = {8, 1, 3, 4, 0, 2, 7, 6, 5};   
    const float tileSize = 300.f;


    // ---- Variables para el grafo y el A* ----
    Grafo grafo; // matriz de adyacencia 9x9
    const Estado meta(std::array<int, 9>{1, 2, 3, 4, 5, 6, 7, 8, 0}); // tablero meta
    std::vector<Estado> camino;  // pasos de la solucion
    size_t paso = 0;// en que paso de la solucion vamos
    bool resolviendo = false; // true mientras se anima la solucion
    sf::Clock reloj;// controla la velocidad de la animacion

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {//para mantener el juego corriendo
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // tecla ESPACIO = resolver con A*
            if (const auto* tecla = event->getIf<sf::Event::KeyPressed>()) {
                if (tecla->code == sf::Keyboard::Key::Space && !resolviendo) {
                    camino = resolverAStar(Estado(tablero), meta);  // si no hay solucion regresa vacio
                    if (camino.empty()) {
                        cout << "Este tablero no tiene solucion" << endl;
                    }
                    if (camino.size() > 1) {
                        paso = 0;
                        resolviendo = true;
                        reloj.restart();
                    }
                }
            }

            // Detectar clic para mover ficha()
            if (const auto* mover= event->getIf<sf::Event::MouseButtonPressed>()) {
                // resolviendo" bloquea los clics mientras el A* anima la solucion
                if (mover->button == sf::Mouse::Button::Left && !resolviendo) {
                    //// Calcula las coordenadas de píxeles a Fila y Columna
                    int columna = mover->position.x / static_cast<int>(tileSize);
                    int renglon = mover->position.y / static_cast<int>(tileSize);
                    int clickedIdficha = renglon * 3 + columna;//Convierte esa fila y columna de una matriz 
                    //bidimensional (\(3 \times 3\)) a la posición lineal correspondiente

                    // Buscar donde esta el espacio vacio (0)
                    //una vez que haces click aqui verifica si existe espacio para moverse
                    //----"EL MOVIMIENTO"----
                    auto it = find(tablero.begin(), tablero.end(), 0);
                    int posiobjficha = static_cast<int>(distance(tablero.begin(), it));

                    // Verificar si son adyacentes
                    //----DISTANCIA MANHATTAN----
                    //  consulta la matriz de adyacencia del grafo
                    if (grafo.EsAdyacente(clickedIdficha, posiobjficha)) {
                        std::swap(tablero[clickedIdficha], tablero[posiobjficha]);
                        //swap: si el movimiento es válido, intercambia 
                        //las posiciones de la ficha cliqueada y el cero, alterando el estado del tablero.
                    }
                }
            }
        }

        // animacion de la solucion (un paso cada 0.4 segundos)
        if (resolviendo && reloj.getElapsedTime().asSeconds() > 0.4f) {
            ++paso;
            tablero = camino[paso].obtener();// el tablero pasa al siguiente estado del camino
            reloj.restart();
            if (paso + 1 >= camino.size()) resolviendo = false;  // llego a la meta
        }

        window.clear(sf::Color(248, 245, 235));//fondo

        // Dibujar las 8 fichas
        sf::RectangleShape tile({tileSize - 6.f, tileSize - 6.f});
        for (int i = 0; i < 9; ++i) {
            if (tablero[i] == 0) continue;//cuadro vacio(si encuentra el 0 lo salta)

            int row = i / 3;
            int col = i % 3;
            //crea los cuadros con espacio entre ellos (6 pixeles)
            tile.setPosition({col * tileSize + 3.f, row * tileSize + 3.f});
            
            // --- ASIGNACIÓN DE LA PALETA DE COLORES ---
            int colorType = tablero[i] % 5;

            if (colorType == 0) {
                tile.setFillColor(sf::Color(255, 236, 142));
            } 
            else if (colorType == 1) {
                tile.setFillColor(sf::Color(198, 201, 84));
            } 
            else if (colorType == 2) {
                tile.setFillColor(sf::Color(102, 116, 54));
            } 
            else if (colorType == 3) {
                tile.setFillColor(sf::Color(217, 130, 141));
            } 
            else {
                tile.setFillColor(sf::Color(98, 30, 62));
            }
            // ------------------------------------------

            window.draw(tile);
        }
        window.display();//resultado final
    }

    return 0;
}

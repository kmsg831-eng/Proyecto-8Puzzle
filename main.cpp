#include <SFML/Graphics.hpp>
#include <array>
#include <algorithm>
#include <cmath>

int main() {
    sf::RenderWindow window(sf::VideoMode({900, 900}), "8-Puzzle");//dice cuanto de va a abrir la ventana
    window.setFramerateLimit(60);

    // Tablero inicial (0 representa el espacio vacio)
    std::array<int, 9> board = {1, 2, 3, 4, 5, 6, 7, 0, 8};
    const float tileSize = 300.f;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {//para mantener el juego corriendo
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Detectar clic para mover ficha()
            if (const auto* mover= event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mover->button == sf::Mouse::Button::Left) {
                    //// Calcula las coordenadas de píxeles a Fila y Columna
                    int columna = mover->position.x / static_cast<int>(tileSize);
                    int renglon = mover->position.y / static_cast<int>(tileSize);
                    int clickedIdx = renglon * 3 + columna;//Convierte esa fila y columna de una matriz 
                    //bidimensional (\(3 \times 3\)) a la posición lineal correspondiente

                    // Buscar donde esta el espacio vacio (0)
                    //una vez que haces click aqui verifica si existe espacio para moverse
                    auto it = std::find(board.begin(), board.end(), 0);
                    int emptyIdx = static_cast<int>(std::distance(board.begin(), it));
                    int finalrengl = emptyIdx / 3;
                    int finalcolum= emptyIdx % 3;

                    // Verificar si son adyacentes
                    if (std::abs(renglon-finalrengl) + std::abs(columna - finalcolum) == 1) {
                        std::swap(board[clickedIdx], board[emptyIdx]);
                        //swap: si el movimiento es válido, intercambia 
                        //las posiciones de la ficha cliqueada y el cero, alterando el estado del tablero.
                    }
                }
            }
        }

        window.clear(sf::Color(20,20,20));//fondo

        // Dibujar las 8 fichas
        sf::RectangleShape tile({tileSize - 6.f, tileSize - 6.f});
        for (int i = 0; i < 9; ++i) {
            if (board[i] == 0) continue;//cuadro vacio(si encutra el 0 lo salta)

            int row = i / 3;
            int col = i % 3;
            //crea los cuadros con espacio entre ellos (6 pixeles)
            tile.setPosition({col * tileSize + 3.f, row * tileSize + 3.f});
            
            // --- ASIGNACIÓN DE LA PALETA DE COLORES ---
            int colorType = board[i] % 5;

            if (colorType == 0) {
                // BLUSH ROSE
                tile.setFillColor(sf::Color(220, 79, 124));
            } 
            else if (colorType == 1) {
                // TOMATO JAM
                tile.setFillColor(sf::Color(196, 43, 52));
            } 
            else if (colorType == 2) {
                // VANILLA CUSTARD
                tile.setFillColor(sf::Color(252, 233, 171));
            } 
            else if (colorType == 3) {
                // PRINCETON ORANGE
                tile.setFillColor(sf::Color(252, 138, 45));
            } 
            else {
                // OLIVE
                tile.setFillColor(sf::Color(158, 152, 32));
            }
            // ------------------------------------------

            window.draw(tile);
        }
        window.display();//resultado final
    }

    return 0;
}

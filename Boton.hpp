#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// Boton rectangular con texto centrado. Sirve para cualquier pantalla del juego.
class Boton {
public:
    // fuente: tipo de letra | etiqueta: texto del boton
    // posicion: esquina superior izquierda | tamano: ancho y alto
    Boton(const sf::Font& fuente, const std::string& etiqueta,
          sf::Vector2f posicion, sf::Vector2f tamano)
        : texto(fuente, etiqueta, 36) {
        forma.setSize(tamano);
        forma.setPosition(posicion);
        forma.setFillColor(sf::Color(216, 164, 175));   // rosa
        forma.setOutlineThickness(-4.f);                // borde hacia adentro
        forma.setOutlineColor(sf::Color(128, 0, 32));   // borgoña
        texto.setFillColor(sf::Color::Black);

        // centrar el texto dentro del boton
        sf::FloatRect caja = texto.getLocalBounds();
        texto.setOrigin({caja.position.x + caja.size.x / 2.f,
                         caja.position.y + caja.size.y / 2.f});
        texto.setPosition({posicion.x + tamano.x / 2.f,
                           posicion.y + tamano.y / 2.f});
    }

    // true si el punto (clic del mouse) cae dentro del boton
    bool contiene(sf::Vector2i punto) const {
        return forma.getGlobalBounds().contains(sf::Vector2f(punto));
    }

    // dibuja el boton en la ventana
    void dibujar(sf::RenderWindow& ventana) const {
        ventana.draw(forma);
        ventana.draw(texto);
    }

private:
    sf::RectangleShape forma;   // rectangulo del boton
    sf::Text texto;             // etiqueta centrada
};

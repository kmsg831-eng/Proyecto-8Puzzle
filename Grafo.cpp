#include "Grafo.hpp"
#include <cstdlib>

// Construye la matriz de adyacencia 9x9: dos casillas son vecinas si su distancia Manhattan es 1
Grafo::Grafo() {
    for (int i = 0; i < 9; i++) {          // renglones
        for (int j = 0; j < 9; j++) {      // columnas
            int distancia = std::abs(i / 3 - j / 3) + std::abs(i % 3 - j % 3);
            matrizaby[i][j] = (distancia == 1) ? 1 : 0;
        }
    }
}

// true si la casilla a y la casilla b son vecinas
bool Grafo::EsAdyacente(int a, int b) const {
    if (a < 0 || a > 8 || b < 0 || b > 8) return false;
    return matrizaby[a][b] == 1;
}

// devuelve las casillas vecinas de la casilla i
std::vector<int> Grafo::vecinos(int i) const {
    std::vector<int> vecino;
    if (i < 0 || i > 8) return vecino;
    for (int j = 0; j < 9; j++) {
        if (matrizaby[i][j] == 1) {
            vecino.push_back(j);
        }
    }
    return vecino;
}

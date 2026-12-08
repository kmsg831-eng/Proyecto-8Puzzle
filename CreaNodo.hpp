#pragma once
#include "Estado.hpp"

class nodo {
public:
    Estado estado;
    nodo* padre;
    int g;   // costo real desde el inicio
    int h;   // heuristica
    int f;   // f = g + h

    nodo(const Estado &estado, nodo* padre, int g, int h)
        : estado(estado), padre(padre), g(g), h(h), f(g+h) {}
};

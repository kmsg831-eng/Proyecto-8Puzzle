#pragma oncee
#include"Estado.hpp"
#include <iostream>

using namespace std;

class nodo {
    public:
        Estado estado;
        nodo* padre;
        int g;//costo
        int h;//heurista
        int f;//funcion de tiempo de algortimo a*
        nodo(const Estado &estado,nodo* padre,int g,int h):estado (estado),padre(padre),g(g),h(h),f(g+h){} 
};
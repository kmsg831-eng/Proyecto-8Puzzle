#pragma once
#include <array>
#include <vector>
#include<iostream>
using namespace std;

class Estado {
public:
    Estado() : casillas{} {}
    Estado(const std::array<int, 9>& c) : casillas(c) {}

    int posicionVacio() const;
    vector<Estado> sucesores() const;       // tableros tras mover el 0
    int heuristica(const Estado& meta) const;    // distancia Manhattan
    bool esResoluble(const Estado& meta) const;

    bool operator==(const Estado& o) const { return casillas == o.casillas; }
    bool operator!=(const Estado& o) const { return casillas != o.casillas; }
    bool operator<(const Estado& o) const { return casillas < o.casillas; }  // para std::map

    const array<int, 9>& obtener() const { return casillas; }

    Estado aleatorio(int pasoslegales)const;//los que si se pueden resolver en aletorio

private:
    int inversiones()const;
    array<int, 9> casillas;
};

#include"Estado.hpp"
#include"Grafo.hpp"
#include<array>
#include<algorithm>
#include<string>
#include<vector>
#include<random>
#include<iostream>
using namespace std;

int Estado::posicionVacio() const{
    return find(casillas.begin(),casillas.end(),0)-casillas.begin();
}//devueleve en que casilla esta el 0 (segun el arreglo)
vector<Estado>Estado::sucesores() const{
    static Grafo grafo;
    vector<Estado> resultado;
    int vacio=posicionVacio();
    for (auto v : grafo.vecinos(vacio))//esta que no existan vecinos
    {
        array<int,9>nuevo=casillas;//copia del tablero
        swap(nuevo[vacio],nuevo[v]);//hace el movimiento
        resultado.push_back(Estado(nuevo));//guarda el nuevo tablero en la lista
    }
    return resultado;
}     // tableros tras mover el 0(toma el cuales pueden ser las casillas que toma 0)
int Estado::heuristica(const Estado& meta) const{
    int heu=0;
    for (size_t i = 0; i < 9; ++i)
    {
        if (casillas[i]==0)
        {
            continue;
        }
        int j = static_cast<int>(find(meta.casillas.begin(), meta.casillas.end(), casillas[i]) - meta.casillas.begin());
        //busca la meta donde deberia de estar la casilla[i]
        int fila = static_cast<int>(i / 3);
        int columna = static_cast<int>(i % 3);
        heu += std::abs(fila - j / 3) + std::abs(columna - j % 3);
    }
    return heu;

}    // distancia Manhattan(cuanto falta para llegar a la meta)
int Estado::inversiones() const{
    int inv = 0;
    for (int i = 0; i < 9; ++i)
        for (int j = i + 1; j < 9; ++j)
            if (casillas[i] && casillas[j] && casillas[i] > casillas[j]) ++inv;
    return inv;
}
bool Estado::esResoluble(const Estado& meta) const{
     return inversiones() % 2 == meta.inversiones() % 2;
}//tablero puede llegar a la meta

Estado Estado::aleatorio(int pasoslegales)const{
    static mt19937 generadornum(random_device{}());//mt generador de numeros/rand num
    Estado act=*this;//llama a meta para ver cual esta
    Estado ant=*this;// // para no repetir el pasado(movimiento)
    for (int i = 0; i < pasoslegales; i++)
    {
        vector<Estado>opciones;
        opciones=act.sucesores();
        opciones.erase(remove(opciones.begin(),opciones.end(),ant),opciones.end());//Quita de las opciones el tablero anterior. 
        //Sin esto, el azar podría mover una ficha y en el siguiente paso devolverla, desperdiciando pasos.(revemo mueve a otro lado/erese borra)
        if (opciones.empty())
        {
            continue;
        }
        uniform_int_distribution<int> elegir(0, static_cast<int>(opciones.size()) - 1);//un índice válido del vector con la misma probabilidad para cada uno.
        ant=act;
        act=opciones[elegir(generadornum)];//genera sig
    }
    return act;
}
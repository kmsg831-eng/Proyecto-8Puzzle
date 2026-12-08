
#include"CreaNodo.hpp"
#include"algortmoA.hpp"
#include<iostream>
#include<queue>
#include<map>
#include<algorithm>
#include<deque>
#include<vector>
using namespace std;

struct ComparaNodo
{
    bool operator()(const nodo* a, const nodo* b) const
    {
        return a->f > b->f;
    }
};

vector<Estado>Astrella(const Estado& inicial,const Estado& meta ){
    if (!inicial.esResoluble(meta))
    {
        return {};
    }
        
    //listas
    deque<nodo> almacen;// dueño de los nodos (los punteros no se invalidan)
    priority_queue<nodo*, std::vector<nodo*>, ComparaNodo> Lisabierta;
    map<Estado, int> ListCerrada;//lista cerrada

    //propiedades de nodo
    almacen.emplace_back(inicial, nullptr, 0, inicial.heuristica(meta));
    Lisabierta.push(&almacen.back());
    ListCerrada[inicial] = 0;
    while (!Lisabierta.empty())
    {
        //buscar el nodo con la funcion de f +bajo para usar queue
        //best nodoo
        nodo* actual=Lisabierta.top();
        Lisabierta.pop();
        
        if (actual->g>ListCerrada[actual->estado])
        {
            continue;
        }   // entrada vieja

        if (actual->estado == meta) 
        {// reconstruir camino
            vector<Estado> camino;
            for (nodo* n = actual; n != nullptr; n = n->padre)
            {
                camino.push_back(n->estado);
            }
            reverse(camino.begin(), camino.end());
            return camino;
        }
            //--MEJOR RECORRIDO--
        for (const Estado& sig : actual->estado.sucesores()) 
        {
            int gNueva = actual->g + 1;
            auto it = ListCerrada.find(sig);
            if (it == ListCerrada.end() || gNueva < it->second) {
                ListCerrada[sig] = gNueva;
                almacen.emplace_back(sig, actual, gNueva, sig.heuristica(meta));
                Lisabierta.push(&almacen.back());
            }
            
        }
        

    }
    return{};//el camino no existe

}


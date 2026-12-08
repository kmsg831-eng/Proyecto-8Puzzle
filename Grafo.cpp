#include"Grafo.hpp"
#include<iostream>
#include<vector>
using namespace std;

Grafo::Grafo(){
    for(int i=0;i<9;i++){//reglones
        for(int j=0;j<9;j++){//columnas
            //distancia Manhattan operacion (abs valor absoluto)
            int distacia=abs((i/3)-(j/3))+abs((i%3)-(j%3));
            //si la distancia es 1 entonces son vecinas: se GUARDA en la matriz
            matrizaby[i][j] = (distacia == 1) ? 1 : 0;
        }
    }
}
bool Grafo::EsAdyacente(const int a,const int b){//la casilla a y b son vecinas
    if (a < 0 || a > 8 || b < 0 || b > 8){ return false;}
    else{ return matrizaby[a][b]==1;}
}
vector<int>Grafo::vecinos(const int i){//da cuales son los vecinos
    vector<int>vecino;
    for(int j=0;j<9;j++){
        if(matrizaby[i][j]==1){
            vecino.push_back(j);
        }
    }
    return vecino;
}

#pragma once
#include<iostream>
#include<vector>
#include<array>
using namespace std;

class Grafo
{
private:
    array<array<int,9>,9>matrizaby{};
public:
    Grafo();
    bool EsAdyacente(const int a,const int b);
    vector<int>vecinos(const int i);
};

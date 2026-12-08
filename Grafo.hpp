#pragma once
#include <array>
#include <vector>

class Grafo {
private:
    std::array<std::array<int, 9>, 9> matrizaby{};

public:
    Grafo();
    bool EsAdyacente(int a, int b) const;
    std::vector<int> vecinos(int i) const;
};

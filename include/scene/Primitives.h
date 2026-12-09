#pragma once
#include <vector>

namespace Primitives {
    // Zwraca wierzchołki (x,y,z) i indeksy dla sześcianu
    void generateCube(std::vector<float>& outVertices, std::vector<unsigned int>& outIndices);
}
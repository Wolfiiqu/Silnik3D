#pragma once
#include <vector>
#include <glm/glm.hpp>

class Mesh {
public:
    Mesh();
    ~Mesh();

    // Inicjalizuje bufor z podanych wierzchołków (Pozycja + Normalne) i indeksów
    void setup(const std::vector<float>& vertices, const std::vector<unsigned int>& indices);
    
    void draw() const;
    void cleanup();

private:
    unsigned int m_vao, m_vbo, m_ebo;
    unsigned int m_indexCount;
};
#pragma once

#include <glm/glm.hpp>

#include <cstdint>
#include <vector>

// Format wierzcholka wspolny dla wszystkich prymitywow.
struct Vertex {
    glm::vec3 position{0.0f};
    glm::vec3 normal{0.0f, 1.0f, 0.0f};
    glm::vec2 texCoord{0.0f};
};

// VAO/VBO/EBO dla jednej siatki trojkatow.
class Mesh {
public:
    Mesh();
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void setup(const std::vector<Vertex>& vertices, const std::vector<std::uint32_t>& indices);
    void draw() const;
    void cleanup();

    std::uint32_t getIndexCount() const { return m_indexCount; }
    bool isValid() const { return m_vao != 0 && m_indexCount > 0; }

private:
    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    unsigned int m_ebo = 0;
    std::uint32_t m_indexCount = 0;
};

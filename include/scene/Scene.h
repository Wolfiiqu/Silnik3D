#pragma once

#include "scene/Node.h"

#include <string>

class Renderer;

// Kontener grafu sceny. Posiada korzen i udostepnia operacje update/render.
class Scene {
public:
    explicit Scene(std::string name = "Scene");

    Node& getRoot() { return m_root; }
    const Node& getRoot() const { return m_root; }

    void update(float deltaTime);
    void render(Renderer& renderer) const;
    void clear();

    const std::string& getName() const { return m_name; }

private:
    std::string m_name;
    Node m_root;
};

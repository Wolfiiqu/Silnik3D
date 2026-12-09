#pragma once

#include "graphics/Light.h"
#include "scene/Node.h"

#include <string>

// Wezel swiatla. Pozycja i kierunek wynikaja z transformacji wezla,
// wiec swiatlo mozna bez problemu podczepic do dowolnego obiektu.
class LightNode : public Node {
public:
    LightNode(std::string name, const Light& light);

    Light& light() { return m_light; }
    const Light& light() const { return m_light; }

protected:
    void renderSelf(Renderer& renderer, const glm::mat4& worldMatrix) const override;

private:
    Light m_light;
};

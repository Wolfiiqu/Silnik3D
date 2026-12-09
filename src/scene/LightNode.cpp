#include "scene/LightNode.h"

#include "graphics/Renderer.h"

#include <utility>

LightNode::LightNode(std::string name, const Light& light)
    : Node(std::move(name)), m_light(light) {}

void LightNode::renderSelf(Renderer& renderer, const glm::mat4& worldMatrix) const {
    renderer.submitLight(m_light, worldMatrix);
}

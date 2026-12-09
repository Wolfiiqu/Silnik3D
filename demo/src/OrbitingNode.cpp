#include "OrbitingNode.h"

#include <utility>

OrbitingNode::OrbitingNode(std::string name, float degreesPerSecond)
    : Node(std::move(name)), m_degreesPerSecond(degreesPerSecond) {}

void OrbitingNode::updateSelf(float deltaTime) {
    transform().rotation.y += m_degreesPerSecond * deltaTime;
}

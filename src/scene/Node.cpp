#include "scene/Node.h"

#include <algorithm>

Node::Node(std::string name) : m_name(std::move(name)) {}

Node::~Node() = default;

Node* Node::addChild(std::shared_ptr<Node> child) {
    if (!child) {
        return nullptr;
    }
    child->m_parent = this;
    Node* raw = child.get();
    m_children.push_back(std::move(child));
    return raw;
}

std::shared_ptr<Node> Node::removeChild(Node* child) {
    const auto it = std::find_if(m_children.begin(), m_children.end(),
                                 [child](const std::shared_ptr<Node>& candidate) {
                                     return candidate.get() == child;
                                 });
    if (it == m_children.end()) {
        return nullptr;
    }
    std::shared_ptr<Node> result = *it;
    m_children.erase(it);
    result->m_parent = nullptr;
    return result;
}

void Node::clearChildren() {
    for (const std::shared_ptr<Node>& child : m_children) {
        child->m_parent = nullptr;
    }
    m_children.clear();
}

bool Node::isActiveInHierarchy() const {
    const Node* node = this;
    while (node) {
        if (!node->m_visible) {
            return false;
        }
        node = node->m_parent;
    }
    return true;
}

glm::mat4 Node::getWorldMatrix() const {
    if (m_parent) {
        return m_parent->getWorldMatrix() * m_transform.getLocalMatrix();
    }
    return m_transform.getLocalMatrix();
}

void Node::update(float deltaTime) {
    if (!m_visible) {
        return;
    }
    updateSelf(deltaTime);
    for (const std::shared_ptr<Node>& child : m_children) {
        child->update(deltaTime);
    }
}

void Node::render(Renderer& renderer, const glm::mat4& parentWorldMatrix) const {
    if (!m_visible) {
        return;
    }
    const glm::mat4 worldMatrix = parentWorldMatrix * m_transform.getLocalMatrix();
    renderSelf(renderer, worldMatrix);
    for (const std::shared_ptr<Node>& child : m_children) {
        child->render(renderer, worldMatrix);
    }
}

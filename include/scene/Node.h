#pragma once

#include "math/Transform.h"

#include <glm/glm.hpp>

#include <memory>
#include <string>
#include <vector>

class Renderer;

// Bazowy wezel grafu sceny. Kazdy wezel ma lokalna transformacje,
// wskaznik na rodzica i liste dzieci. To wlasnie tutaj realizowana jest
// hierarchia klas oraz dziedziczenie transformacji.
class Node {
public:
    explicit Node(std::string name = "Node");
    virtual ~Node();

    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;

    const std::string& getName() const { return m_name; }
    void setName(const std::string& name) { m_name = name; }

    Transform& transform() { return m_transform; }
    const Transform& transform() const { return m_transform; }

    Node* getParent() const { return m_parent; }
    const std::vector<std::shared_ptr<Node>>& getChildren() const { return m_children; }

    Node* addChild(std::shared_ptr<Node> child);
    std::shared_ptr<Node> removeChild(Node* child);
    void clearChildren();

    bool isVisible() const { return m_visible; }
    void setVisible(bool visible) { m_visible = visible; }
    bool isActiveInHierarchy() const;

    glm::mat4 getWorldMatrix() const;

    virtual void update(float deltaTime);
    void render(Renderer& renderer, const glm::mat4& parentWorldMatrix) const;

protected:
    virtual void updateSelf(float deltaTime) { (void)deltaTime; }
    virtual void renderSelf(Renderer& renderer, const glm::mat4& worldMatrix) const {
        (void)renderer;
        (void)worldMatrix;
    }

private:
    std::string m_name;
    Transform m_transform;
    Node* m_parent = nullptr;
    std::vector<std::shared_ptr<Node>> m_children;
    bool m_visible = true;
};

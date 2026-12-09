#include "scene/Entity.h"

#include "graphics/Renderer.h"

#include <utility>

Entity::Entity(std::string name,
               std::shared_ptr<Mesh> mesh,
               std::shared_ptr<Material> material)
    : Node(std::move(name)),
      m_mesh(std::move(mesh)),
      m_material(std::move(material)) {
    if (!m_mesh) {
        m_mesh = std::make_shared<Mesh>();
    }
    if (!m_material) {
        m_material = std::make_shared<Material>();
    }
}

void Entity::setMesh(std::shared_ptr<Mesh> mesh) {
    m_mesh = mesh ? std::move(mesh) : std::make_shared<Mesh>();
}

void Entity::setMaterial(std::shared_ptr<Material> material) {
    m_material = material ? std::move(material) : std::make_shared<Material>();
}

void Entity::renderSelf(Renderer& renderer, const glm::mat4& worldMatrix) const {
    renderer.submit(*this, worldMatrix);
}

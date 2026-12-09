#pragma once

#include "graphics/Material.h"
#include "graphics/Mesh.h"
#include "scene/Node.h"

#include <memory>

// Wezel posiadajacy geometrie i material - czyli renderowalny obiekt sceny.
class Entity : public Node {
public:
    Entity(std::string name,
           std::shared_ptr<Mesh> mesh,
           std::shared_ptr<Material> material);

    const Mesh& getMesh() const { return *m_mesh; }
    Mesh& getMesh() { return *m_mesh; }
    void setMesh(std::shared_ptr<Mesh> mesh);

    const Material& getMaterial() const { return *m_material; }
    Material& getMaterial() { return *m_material; }
    void setMaterial(std::shared_ptr<Material> material);

    bool castsShadowHint() const { return m_castsShadowHint; }
    void setCastsShadowHint(bool value) { m_castsShadowHint = value; }

protected:
    void renderSelf(Renderer& renderer, const glm::mat4& worldMatrix) const override;

private:
    std::shared_ptr<Mesh> m_mesh;
    std::shared_ptr<Material> m_material;
    bool m_castsShadowHint = true;
};

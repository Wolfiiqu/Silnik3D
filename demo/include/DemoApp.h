#pragma once

#include "core/Application.h"
#include "graphics/Camera.h"
#include "graphics/Hud.h"
#include "scene/Scene.h"

#include <memory>
#include <string>
#include <vector>

class Entity;
class Mesh;
class Texture;
class Material;

class DemoApp : public Application {
public:
    DemoApp();

protected:
    void onStart() override;
    void onUpdate(float deltaTime) override;
    void onRender() override;

private:
    void loadAssets();
    void buildScene();
    void handleInput(float deltaTime);
    void drawHud();

    std::shared_ptr<Mesh> makeMesh(const std::string& primitive);
    std::shared_ptr<Entity> addEntity(const std::string& name,
                                      const std::shared_ptr<Mesh>& mesh,
                                      const std::shared_ptr<Material>& material,
                                      const glm::vec3& position,
                                      const glm::vec3& scale = glm::vec3(1.0f),
                                      Node* parent = nullptr);

    Scene m_scene;
    Camera m_camera;
    Hud m_hud;

    std::shared_ptr<Mesh> m_cubeMesh;
    std::shared_ptr<Mesh> m_sphereMesh;
    std::shared_ptr<Mesh> m_planeMesh;
    std::shared_ptr<Mesh> m_cylinderMesh;
    std::shared_ptr<Mesh> m_coneMesh;
    std::shared_ptr<Mesh> m_torusMesh;

    std::shared_ptr<Texture> m_checkerTexture;
    std::shared_ptr<Texture> m_crateTexture;
    std::shared_ptr<Texture> m_planetTexture;
    std::shared_ptr<Texture> m_metalTexture;

    std::shared_ptr<Material> m_groundMaterial;
    std::shared_ptr<Material> m_crateMaterial;
    std::shared_ptr<Material> m_sunMaterial;
    std::shared_ptr<Material> m_rockMaterial;
    std::shared_ptr<Material> m_planetMaterial;
    std::shared_ptr<Material> m_moonMaterial;
    std::shared_ptr<Material> m_marsMaterial;
    std::shared_ptr<Material> m_ringMaterial;
    std::shared_ptr<Material> m_metalMaterial;
    std::shared_ptr<Material> m_emissiveRingMaterial;

    bool m_hudInitialized = false;
    bool m_hudVisible = true;
    bool m_paused = false;
    float m_animationTime = 0.0f;
};

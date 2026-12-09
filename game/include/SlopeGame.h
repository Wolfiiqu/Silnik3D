#pragma once

#include "core/Application.h"
#include "graphics/Camera.h"
#include "graphics/Hud.h"
#include "scene/Scene.h"

#include <glm/glm.hpp>

#include <memory>
#include <random>
#include <string>
#include <vector>

class Entity;
class Material;
class Mesh;
class Texture;

// Prosta gra typu "endless runner" inspirowana grą Slope.
// Kula toczy się w nieskończoność po pochyłym torze, a gracz omija
// przeszkody, sterując w lewo/prawo. Świat przesuwa się w stronę kamery,
// dzięki czemu tor nigdy się nie kończy.
class SlopeGame : public Application {
public:
    SlopeGame();

protected:
    void onStart() override;
    void onUpdate(float deltaTime) override;
    void onRender() override;

private:
    struct Obstacle {
        std::shared_ptr<Entity> entity;
        float x = 0.0f;
    };

    struct Row {
        float z = 0.0f;
        std::vector<Obstacle> obstacles; // 1 lub 2 widoczne przeszkody
    };

    void buildScene();
    void resetGame();
    void randomizeRow(Row& row, float z);
    void updateWorld(float deltaTime);
    void updateBall(float deltaTime);
    void updateCamera(float deltaTime);
    bool checkCollision() const;
    void drawHud();

    std::shared_ptr<Mesh> makeMesh(const std::string& primitive);

    std::shared_ptr<Mesh> m_ballMesh;
    std::shared_ptr<Mesh> m_cubeMesh;
    std::shared_ptr<Mesh> m_planeMesh;
    std::shared_ptr<Material> m_trackMaterial;
    std::shared_ptr<Material> m_railMaterial;
    std::shared_ptr<Material> m_obstacleMaterial;
    std::shared_ptr<Material> m_ballMaterial;
    std::shared_ptr<Material> m_stripeMaterial;

    Scene m_scene;
    Camera m_camera;
    std::shared_ptr<Entity> m_ball;
    std::vector<Row> m_rows;
    std::vector<std::shared_ptr<Entity>> m_groundTiles;
    std::vector<std::shared_ptr<Entity>> m_stripes;

    Hud m_hud;
    bool m_hudInitialized = false;

    std::mt19937 m_rng{2024u};

    float m_ballX = 0.0f;
    float m_ballVelocityX = 0.0f;
    glm::vec3 m_ballRotation{0.0f};
    float m_cameraX = 0.0f;
    float m_speed = 12.0f;
    float m_distance = 0.0f;
    float m_best = 0.0f;
    bool m_gameOver = false;
    bool m_paused = false;

    glm::vec4 m_ballBaseColor{1.0f};
    glm::vec3 m_ballBaseEmissive{0.0f};
    float m_ballBaseEmissiveStrength = 0.0f;
};

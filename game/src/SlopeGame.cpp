#include "SlopeGame.h"

#include "graphics/Light.h"
#include "graphics/Material.h"
#include "graphics/Mesh.h"
#include "graphics/Texture.h"
#include "scene/Entity.h"
#include "scene/LightNode.h"
#include "scene/Node.h"
#include "scene/Primitives.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace {

constexpr float kSlopeAngle = -10.0f;      // nachylenie toru w stopniach
constexpr float kBallRadius = 0.8f;
constexpr float kBallMaxX = 4.7f;
constexpr float kTrackHalfWidth = 6.0f;
constexpr float kBaseSpeed = 12.0f;
constexpr float kMaxSpeed = 32.0f;
constexpr float kSpeedPerMeter = 0.02f;

constexpr float kLaneX[3] = {-4.0f, 0.0f, 4.0f};
constexpr float kObstacleHalfX = 0.65f;
constexpr float kObstacleHalfZ = 0.55f;
constexpr float kObstacleHeight = 1.4f;

constexpr int kRowCount = 8;
constexpr float kRowRecycleZ = 18.0f;
constexpr float kRowGapBase = 20.0f;
constexpr float kRowGapPerSpeed = 0.55f;

constexpr int kGroundTileCount = 18;
constexpr float kGroundTileLength = 20.0f;
constexpr float kGroundRecycleZ = 30.0f;

constexpr int kStripeCount = 9;
constexpr float kStripeGap = 9.0f;
constexpr float kStripeSpan = kStripeCount * kStripeGap;

float approach(float current, float target, float rate, float dt) {
    return current + (target - current) * (1.0f - std::exp(-rate * dt));
}

} // namespace

SlopeGame::SlopeGame()
    : Application(1280, 720, "SLOPE 3D - gra") {
    setBaseTitle("SLOPE 3D - gra");
}

void SlopeGame::onStart() {
    auto& settings = getRenderer().settings();
    settings.clearColor = glm::vec3(0.02f, 0.03f, 0.055f);
    settings.fogColor = settings.clearColor;
    settings.fog = true;
    settings.fogStart = 40.0f;
    settings.fogEnd = 150.0f;
    settings.ambientStrength = 0.26f;
    settings.textures = true;
    settings.cullFace = true;

    m_hudInitialized = m_hud.initialize();

    buildScene();
    resetGame();

    getWindow().setVSync(true);

    m_camera.setClipPlanes(0.1f, 400.0f);
    m_camera.setFOV(62.0f);

    std::cout << "\n=== SLOPE 3D - STEROWANIE ===\n"
              << "A / D lub strzalki - zmiana pasa\n"
              << "R                  - restart gry\n"
              << "P                  - pauza\n"
              << "ESC                - wyjscie\n"
              << "Kula jedzie sama, omijaj czerwone przeszkody.\n\n";
}

std::shared_ptr<Mesh> SlopeGame::makeMesh(const std::string& primitive) {
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;

    if (primitive == "cube") {
        Primitives::generateCube(vertices, indices);
    } else if (primitive == "sphere") {
        Primitives::generateSphere(1.0f, 48, 28, vertices, indices);
    } else if (primitive == "plane") {
        Primitives::generatePlane(1.0f, 1, vertices, indices);
    }

    auto mesh = std::make_shared<Mesh>();
    mesh->setup(vertices, indices);
    return mesh;
}

void SlopeGame::buildScene() {
    m_ballMesh = makeMesh("sphere");
    m_cubeMesh = makeMesh("cube");
    m_planeMesh = makeMesh("plane");

    auto trackTexture = Texture::makeCheckerboard(256, 8,
                                                  glm::vec3(0.035f, 0.05f, 0.08f),
                                                  glm::vec3(0.075f, 0.11f, 0.18f));
    auto ballTexture = Texture::makeCheckerboard(256, 6,
                                                 glm::vec3(0.82f, 0.88f, 0.97f),
                                                 glm::vec3(0.28f, 0.4f, 0.58f));
    auto obstacleTexture = Texture::makeCheckerboard(256, 4,
                                                     glm::vec3(0.85f, 0.22f, 0.08f),
                                                     glm::vec3(0.5f, 0.06f, 0.04f));

    m_trackMaterial = Material::createTextured(trackTexture, 24.0f, 0.15f);
    m_trackMaterial->baseColor = glm::vec4(0.7f, 0.82f, 1.0f, 1.0f);
    m_trackMaterial->uvScale = glm::vec2(1.0f);

    m_railMaterial = Material::create(glm::vec4(0.34f, 0.42f, 0.58f, 1.0f), 96.0f, 0.9f);
    m_railMaterial->emissive = glm::vec3(0.03f, 0.12f, 0.25f);
    m_railMaterial->emissiveStrength = 0.5f;

    m_obstacleMaterial = Material::createTextured(obstacleTexture, 48.0f, 0.5f);
    m_obstacleMaterial->baseColor = glm::vec4(1.0f, 0.9f, 0.85f, 1.0f);
    m_obstacleMaterial->emissive = glm::vec3(0.45f, 0.08f, 0.02f);
    m_obstacleMaterial->emissiveStrength = 0.6f;

    m_ballMaterial = Material::createTextured(ballTexture, 128.0f, 1.0f);
    m_ballMaterial->baseColor = glm::vec4(0.9f, 0.96f, 1.0f, 1.0f);
    m_ballMaterial->emissive = glm::vec3(0.08f, 0.3f, 0.55f);
    m_ballMaterial->emissiveStrength = 0.5f;

    m_stripeMaterial = Material::create(glm::vec4(0.35f, 0.95f, 1.0f, 1.0f), 64.0f, 0.3f);
    m_stripeMaterial->emissive = glm::vec3(0.15f, 0.7f, 1.0f);
    m_stripeMaterial->emissiveStrength = 0.9f;

    m_ballBaseColor = m_ballMaterial->baseColor;
    m_ballBaseEmissive = m_ballMaterial->emissive;
    m_ballBaseEmissiveStrength = m_ballMaterial->emissiveStrength;

    // Caly tor jest lekko pochylony, zeby kula jechala "w dol".
    auto trackRoot = std::make_shared<Node>("TrackRoot");
    trackRoot->transform().rotation.x = kSlopeAngle;
    Node* root = m_scene.getRoot().addChild(trackRoot);

    // Swiatlo kierunkowe (chlodne, z gory i przodu).
    auto* keyLight = root->addChild(std::make_shared<LightNode>(
        "KeyLight", Light::directional(glm::vec3(0.30f, -1.0f, 0.45f),
                                       glm::vec3(0.62f, 0.76f, 1.0f), 1.1f)));
    (void)keyLight;

    // Podloze: ruchome kafelki, dzieki ktorym widac predkosc.
    for (int i = 0; i < kGroundTileCount; ++i) {
        auto tile = std::make_shared<Entity>("GroundTile" + std::to_string(i),
                                             m_planeMesh, m_trackMaterial);
        tile->transform().scale = glm::vec3(13.0f, 1.0f, kGroundTileLength);
        tile->transform().position = glm::vec3(0.0f, 0.0f,
                                              20.0f - static_cast<float>(i) * kGroundTileLength);
        root->addChild(tile);
        m_groundTiles.push_back(tile);
    }

    // Bariery po bokach toru.
    for (int side = -1; side <= 1; side += 2) {
        auto rail = std::make_shared<Entity>(side < 0 ? "RailLeft" : "RailRight",
                                             m_cubeMesh, m_railMaterial);
        rail->transform().position = glm::vec3(static_cast<float>(side) * (kTrackHalfWidth + 0.15f),
                                               0.35f, -150.0f);
        rail->transform().scale = glm::vec3(0.45f, 0.9f, 380.0f);
        root->addChild(rail);
    }

    // Neonowe paski na torze - dodatkowy wskaznik predkosci.
    for (int i = 0; i < kStripeCount; ++i) {
        auto stripe = std::make_shared<Entity>("Stripe" + std::to_string(i),
                                               m_cubeMesh, m_stripeMaterial);
        stripe->transform().scale = glm::vec3(11.6f, 0.03f, 0.14f);
        stripe->transform().position = glm::vec3(0.0f, 0.035f,
                                                 6.0f - static_cast<float>(i) * kStripeGap);
        root->addChild(stripe);
        m_stripes.push_back(stripe);
    }

    // Kula gracza + swiatlo punktowe, ktore jedzie razem z nia.
    m_ball = std::make_shared<Entity>("Ball", m_ballMesh, m_ballMaterial);
    m_ball->transform().scale = glm::vec3(kBallRadius);
    m_ball->transform().position = glm::vec3(0.0f, kBallRadius, 0.0f);
    root->addChild(m_ball);
    m_ball->addChild(std::make_shared<LightNode>(
        "BallLight", Light::point(glm::vec3(0.3f, 0.8f, 1.0f), 3.0f, 16.0f)));

    // Rzedy przeszkod. Kazdy rzad ma dwa obiekty - widocznosc ustala losowanie.
    const float gap = kRowGapBase + kBaseSpeed * kRowGapPerSpeed;
    for (int i = 0; i < kRowCount; ++i) {
        Row row;
        row.z = -30.0f - static_cast<float>(i) * gap;
        for (int j = 0; j < 2; ++j) {
            Obstacle obstacle;
            obstacle.entity = std::make_shared<Entity>(
                "Obstacle" + std::to_string(i) + "_" + std::to_string(j),
                m_cubeMesh, m_obstacleMaterial);
            obstacle.entity->transform().scale = glm::vec3(1.3f, kObstacleHeight, 1.1f);
            obstacle.entity->setVisible(false);
            root->addChild(obstacle.entity);
            row.obstacles.push_back(obstacle);
        }
        m_rows.push_back(row);
    }
}

void SlopeGame::randomizeRow(Row& row, float z) {
    row.z = z;

    const int laneA = static_cast<int>(m_rng() % 3u);
    const int laneB = (laneA + 1 + static_cast<int>(m_rng() % 2u)) % 3;
    const unsigned int threshold = m_speed > 20.0f ? 62u : 45u;
    const int count = (m_rng() % 100u < threshold) ? 2 : 1;
    const int lanes[2] = {laneA, laneB};

    for (int i = 0; i < 2; ++i) {
        Obstacle& obstacle = row.obstacles[i];
        if (i < count) {
            obstacle.x = kLaneX[lanes[i]];
            obstacle.entity->setVisible(true);
            obstacle.entity->transform().position =
                glm::vec3(obstacle.x, kObstacleHeight * 0.5f, row.z);
        } else {
            obstacle.entity->setVisible(false);
        }
    }
}

void SlopeGame::resetGame() {
    m_ballX = 0.0f;
    m_ballVelocityX = 0.0f;
    m_ballRotation = glm::vec3(0.0f);
    m_cameraX = 0.0f;
    m_speed = kBaseSpeed;
    m_distance = 0.0f;
    m_gameOver = false;
    m_paused = false;

    m_ballMaterial->baseColor = m_ballBaseColor;
    m_ballMaterial->emissive = m_ballBaseEmissive;
    m_ballMaterial->emissiveStrength = m_ballBaseEmissiveStrength;

    m_ball->transform().position = glm::vec3(0.0f, kBallRadius, 0.0f);
    m_ball->transform().rotation = glm::vec3(0.0f);

    const float gap = kRowGapBase + kBaseSpeed * kRowGapPerSpeed;
    for (int i = 0; i < static_cast<int>(m_rows.size()); ++i) {
        randomizeRow(m_rows[static_cast<std::size_t>(i)],
                     -30.0f - static_cast<float>(i) * gap);
    }
}

void SlopeGame::updateWorld(float deltaTime) {
    const float dz = m_speed * deltaTime;
    m_distance += dz;
    m_speed = std::min(kMaxSpeed, kBaseSpeed + m_distance * kSpeedPerMeter);
    m_best = std::max(m_best, m_distance);

    for (const std::shared_ptr<Entity>& tile : m_groundTiles) {
        tile->transform().position.z += dz;
        if (tile->transform().position.z > kGroundRecycleZ) {
            tile->transform().position.z -= kGroundTileCount * kGroundTileLength;
        }
    }

    for (const std::shared_ptr<Entity>& stripe : m_stripes) {
        stripe->transform().position.z += dz;
        if (stripe->transform().position.z > 14.0f) {
            stripe->transform().position.z -= kStripeSpan;
        }
    }

    float minZ = 0.0f;
    for (const Row& row : m_rows) {
        minZ = std::min(minZ, row.z);
    }

    const float gap = kRowGapBase + m_speed * kRowGapPerSpeed;
    for (Row& row : m_rows) {
        row.z += dz;
        if (row.z > kRowRecycleZ) {
            randomizeRow(row, minZ - gap);
            minZ = row.z;
        }
        for (Obstacle& obstacle : row.obstacles) {
            obstacle.entity->transform().position.z = row.z;
        }
    }
}

void SlopeGame::updateBall(float deltaTime) {
    Input& input = getInput();
    const float steerLeft = (input.isKeyDown(GLFW_KEY_A) || input.isKeyDown(GLFW_KEY_LEFT)) ? 1.0f : 0.0f;
    const float steerRight = (input.isKeyDown(GLFW_KEY_D) || input.isKeyDown(GLFW_KEY_RIGHT)) ? 1.0f : 0.0f;

    const float maxLateral = 9.0f + m_speed * 0.30f;
    const float targetVelocity = (steerRight - steerLeft) * maxLateral;
    m_ballVelocityX = approach(m_ballVelocityX, targetVelocity, 12.0f, deltaTime);

    m_ballX += m_ballVelocityX * deltaTime;
    if (m_ballX > kBallMaxX) {
        m_ballX = kBallMaxX;
        m_ballVelocityX = 0.0f;
    } else if (m_ballX < -kBallMaxX) {
        m_ballX = -kBallMaxX;
        m_ballVelocityX = 0.0f;
    }

    const float rolledDegrees = glm::degrees((m_speed * deltaTime) / kBallRadius);
    const float sidewaysDegrees = glm::degrees((m_ballVelocityX * deltaTime) / kBallRadius);
    m_ballRotation.x -= rolledDegrees;
    m_ballRotation.z += sidewaysDegrees;
    m_ballRotation.x = std::fmod(m_ballRotation.x, 360.0f);
    m_ballRotation.z = std::fmod(m_ballRotation.z, 360.0f);

    m_ball->transform().position.x = m_ballX;
    m_ball->transform().rotation = m_ballRotation;
}

bool SlopeGame::checkCollision() const {
    const float checkRadius = kBallRadius * 0.9f;
    for (const Row& row : m_rows) {
        if (std::fabs(row.z) > 3.0f) {
            continue;
        }
        for (const Obstacle& obstacle : row.obstacles) {
            if (!obstacle.entity->isVisible()) {
                continue;
            }
            const float nearestX = std::clamp(m_ballX,
                                             obstacle.x - kObstacleHalfX,
                                             obstacle.x + kObstacleHalfX);
            const float nearestZ = std::clamp(0.0f,
                                             row.z - kObstacleHalfZ,
                                             row.z + kObstacleHalfZ);
            const float dx = m_ballX - nearestX;
            const float dz = 0.0f - nearestZ;
            if (dx * dx + dz * dz < checkRadius * checkRadius) {
                return true;
            }
        }
    }
    return false;
}

void SlopeGame::updateCamera(float deltaTime) {
    const float targetX = m_ballX * 0.58f;
    m_cameraX = approach(m_cameraX, targetX, 7.0f, deltaTime);

    const float speedT = std::clamp((m_speed - kBaseSpeed) / (kMaxSpeed - kBaseSpeed),
                                    0.0f, 1.0f);
    const glm::mat4 tilt = glm::rotate(glm::mat4(1.0f),
                                       glm::radians(kSlopeAngle),
                                       glm::vec3(1.0f, 0.0f, 0.0f));

    const glm::vec3 cameraLocal(m_cameraX, 5.0f, 10.8f + speedT * 1.3f);
    const glm::vec3 targetLocal(m_ballX * 0.72f + m_cameraX * 0.28f,
                                1.05f, -9.5f);

    m_camera.setPosition(glm::vec3(tilt * glm::vec4(cameraLocal, 1.0f)));
    m_camera.lookAt(glm::vec3(tilt * glm::vec4(targetLocal, 1.0f)));
    m_camera.setFOV(62.0f + speedT * 8.0f);
}

void SlopeGame::onUpdate(float deltaTime) {
    Input& input = getInput();

    if (input.wasKeyPressed(GLFW_KEY_R)) {
        resetGame();
    }
    if (input.wasKeyPressed(GLFW_KEY_P) && !m_gameOver) {
        m_paused = !m_paused;
    }

    if (!m_paused && !m_gameOver) {
        updateBall(deltaTime);
        updateWorld(deltaTime);

        if (checkCollision()) {
            m_gameOver = true;
            m_best = std::max(m_best, m_distance);
            m_ballMaterial->baseColor = glm::vec4(1.0f, 0.3f, 0.22f, 1.0f);
            m_ballMaterial->emissive = glm::vec3(0.9f, 0.08f, 0.05f);
            m_ballMaterial->emissiveStrength = 0.8f;
        }
    }

    updateCamera(deltaTime);
}

void SlopeGame::drawHud() {
    if (!m_hudInitialized) {
        return;
    }

    const int width = getWindow().getWidth();
    const int height = getWindow().getHeight();

    std::ostringstream status;
    status << "Dystans: " << static_cast<int>(m_distance) << " m"
           << "   Rekord: " << static_cast<int>(m_best) << " m"
           << "   Predkosc: " << std::fixed << std::setprecision(1) << m_speed << " m/s";

    const std::vector<std::string> lines = {
        status.str(),
        "A / D lub strzalki - zmiana pasa",
        "R - restart   P - pauza   ESC - wyjscie"
    };

    const std::string title = "SLOPE 3D";
    const float scale = 1.5f;
    const float lineHeight = Hud::getLineHeight(scale) + 2.0f;

    float panelWidth = Hud::measureTextWidth(title, 2.2f);
    for (const std::string& line : lines) {
        panelWidth = std::max(panelWidth, Hud::measureTextWidth(line, scale));
    }
    const float panelHeight = lineHeight * static_cast<float>(lines.size()) + 50.0f;

    m_hud.beginFrame(width, height);
    m_hud.drawRect(14.0f, 12.0f, panelWidth + 26.0f, panelHeight + 8.0f,
                   glm::vec4(0.02f, 0.03f, 0.05f, 0.6f));
    m_hud.drawText(title, 24.0f, 20.0f, 2.2f, glm::vec4(0.35f, 0.95f, 1.0f, 1.0f));

    float y = 52.0f;
    for (const std::string& line : lines) {
        m_hud.drawText(line, 24.0f, y, scale, glm::vec4(0.85f, 0.9f, 0.97f, 1.0f));
        y += lineHeight;
    }

    if (m_gameOver || m_paused) {
        const float boxWidth = 660.0f;
        const float boxHeight = 200.0f;
        const float boxX = (static_cast<float>(width) - boxWidth) * 0.5f;
        const float boxY = (static_cast<float>(height) - boxHeight) * 0.5f;

        m_hud.drawRect(boxX, boxY, boxWidth, boxHeight,
                       glm::vec4(0.02f, 0.02f, 0.04f, 0.82f));

        const std::string headline = m_gameOver ? "KONIEC GRY" : "PAUZA";
        const glm::vec4 headlineColor = m_gameOver
                                            ? glm::vec4(1.0f, 0.42f, 0.28f, 1.0f)
                                            : glm::vec4(0.35f, 0.95f, 1.0f, 1.0f);
        const float headlineWidth = Hud::measureTextWidth(headline, 2.9f);
        m_hud.drawText(headline, boxX + (boxWidth - headlineWidth) * 0.5f, boxY + 26.0f,
                       2.9f, headlineColor);

        std::string detail;
        std::string hint;
        if (m_gameOver) {
            detail = "Dystans: " + std::to_string(static_cast<int>(m_distance)) +
                     " m   Rekord: " + std::to_string(static_cast<int>(m_best)) + " m";
            hint = "R - zagraj ponownie      ESC - wyjscie";
        } else {
            detail = "Nacisnij P, aby wznowic";
            hint = "R - restart      ESC - wyjscie";
        }

        const float detailWidth = Hud::measureTextWidth(detail, 1.55f);
        m_hud.drawText(detail, boxX + (boxWidth - detailWidth) * 0.5f, boxY + 98.0f,
                       1.55f, glm::vec4(0.88f, 0.92f, 0.98f, 1.0f));

        const float hintWidth = Hud::measureTextWidth(hint, 1.3f);
        m_hud.drawText(hint, boxX + (boxWidth - hintWidth) * 0.5f, boxY + 142.0f,
                       1.3f, glm::vec4(0.62f, 0.7f, 0.82f, 1.0f));
    }

    m_hud.endFrame();
}

void SlopeGame::onRender() {
    getRenderer().render(m_scene, m_camera);
    drawHud();
}

#include "DemoApp.h"

#include "OrbitingNode.h"
#include "graphics/Light.h"
#include "graphics/Material.h"
#include "graphics/Mesh.h"
#include "graphics/Texture.h"
#include "scene/Entity.h"
#include "scene/LightNode.h"
#include "scene/Primitives.h"

#include <GLFW/glfw3.h>

#include <glm/gtc/constants.hpp>

#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>

#ifndef DEMO_ASSET_DIR
#define DEMO_ASSET_DIR ""
#endif

namespace {
std::shared_ptr<Material> tintedTextureMaterial(const std::shared_ptr<Texture>& texture,
                                                const glm::vec4& tint,
                                                float shininess,
                                                float specular,
                                                const glm::vec2& uvScale = glm::vec2(1.0f)) {
    auto material = Material::createTextured(texture, shininess, specular, uvScale);
    material->baseColor = tint;
    return material;
}
} // namespace

DemoApp::DemoApp()
    : Application(1280, 720, "Silnik 3D - demo technologiczne") {
    setBaseTitle("Silnik 3D - demo technologiczne");
}

void DemoApp::onStart() {
    m_hudInitialized = m_hud.initialize();

    loadAssets();
    buildScene();

    getInput().setCursorCaptured(true);
    getWindow().setVSync(true);

    m_camera.reset(glm::vec3(0.0f, 6.0f, 19.0f), -90.0f, -10.0f);
    m_camera.lookAt(glm::vec3(0.0f, 2.8f, 0.0f));
    m_camera.setMovementSpeed(6.0f);

    std::cout << "\n=== STEROWANIE DEMO ===\n"
              << "WSAD + Q/E      - ruch kamery\n"
              << "Mysz            - rozgladanie (Tab przelacza kursor)\n"
              << "Shift           - sprint\n"
              << "Scroll          - zoom (FOV)\n"
              << "R               - reset kamery, 1/2/3 - widoki\n"
              << "L               - oswietlenie ON/OFF\n"
              << "F               - cieniowanie gladkie/plaskie\n"
              << "T               - tekstury ON/OFF\n"
              << "V               - V-Sync ON/OFF\n"
              << "O               - limit FPS (0/30/60/120/144/240)\n"
              << "G               - mgla, C - culling, X - wireframe\n"
              << "H               - HUD, P - pauza animacji\n"
              << "ESC             - wyjscie\n\n";
}

void DemoApp::loadAssets() {
    const std::string assetRoot = std::string(DEMO_ASSET_DIR);

    m_checkerTexture = std::make_shared<Texture>();
    if (!m_checkerTexture->loadFromFile(assetRoot + "/textures/checker.png")) {
        m_checkerTexture->createCheckerboard(256, 8, glm::vec3(0.13f, 0.16f, 0.21f),
                                             glm::vec3(0.72f, 0.76f, 0.82f));
    }

    m_crateTexture = std::make_shared<Texture>();
    if (!m_crateTexture->loadFromFile(assetRoot + "/textures/crate.png")) {
        m_crateTexture->createCheckerboard(256, 4, glm::vec3(0.62f, 0.38f, 0.18f),
                                           glm::vec3(0.34f, 0.2f, 0.09f));
    }

    m_planetTexture = std::make_shared<Texture>();
    if (!m_planetTexture->loadFromFile(assetRoot + "/textures/planet.png")) {
        m_planetTexture->createCheckerboard(256, 8, glm::vec3(0.12f, 0.4f, 0.62f),
                                            glm::vec3(0.2f, 0.62f, 0.28f));
    }

    m_metalTexture = std::make_shared<Texture>();
    if (!m_metalTexture->loadFromFile(assetRoot + "/textures/metal.png")) {
        m_metalTexture->createCheckerboard(256, 16, glm::vec3(0.42f, 0.47f, 0.55f),
                                           glm::vec3(0.7f, 0.75f, 0.82f));
    }

    m_cubeMesh = makeMesh("cube");
    m_sphereMesh = makeMesh("sphere");
    m_planeMesh = makeMesh("plane");
    m_cylinderMesh = makeMesh("cylinder");
    m_coneMesh = makeMesh("cone");
    m_torusMesh = makeMesh("torus");

    m_groundMaterial = tintedTextureMaterial(m_checkerTexture,
                                            glm::vec4(0.52f, 0.58f, 0.64f, 1.0f),
                                            24.0f, 0.2f, glm::vec2(18.0f));
    m_crateMaterial = tintedTextureMaterial(m_crateTexture,
                                           glm::vec4(1.0f, 0.86f, 0.7f, 1.0f),
                                           32.0f, 0.35f);
    m_sunMaterial = Material::create(glm::vec4(1.0f, 0.62f, 0.16f, 1.0f), 8.0f, 0.0f);
    m_sunMaterial->emissive = glm::vec3(1.0f, 0.42f, 0.08f);
    m_sunMaterial->emissiveStrength = 2.2f;

    m_rockMaterial = tintedTextureMaterial(m_checkerTexture,
                                          glm::vec4(0.62f, 0.64f, 0.7f, 1.0f),
                                          48.0f, 0.25f);
    m_planetMaterial = tintedTextureMaterial(m_planetTexture,
                                            glm::vec4(0.72f, 0.9f, 1.0f, 1.0f),
                                            64.0f, 0.3f);
    m_moonMaterial = tintedTextureMaterial(m_checkerTexture,
                                          glm::vec4(0.8f, 0.8f, 0.85f, 1.0f),
                                          40.0f, 0.2f);
    m_marsMaterial = tintedTextureMaterial(m_checkerTexture,
                                          glm::vec4(1.0f, 0.52f, 0.32f, 1.0f),
                                          40.0f, 0.2f);
    m_ringMaterial = tintedTextureMaterial(m_metalTexture,
                                          glm::vec4(0.95f, 0.78f, 0.42f, 1.0f),
                                          96.0f, 0.9f, glm::vec2(3.0f, 1.0f));
    m_metalMaterial = tintedTextureMaterial(m_metalTexture,
                                           glm::vec4(0.72f, 0.8f, 0.92f, 1.0f),
                                           80.0f, 0.8f, glm::vec2(2.0f, 2.0f));
    m_emissiveRingMaterial = Material::create(glm::vec4(0.16f, 0.9f, 1.0f, 1.0f), 64.0f, 0.5f);
    m_emissiveRingMaterial->emissive = glm::vec3(0.05f, 0.7f, 1.0f);
    m_emissiveRingMaterial->emissiveStrength = 1.1f;
}

std::shared_ptr<Mesh> DemoApp::makeMesh(const std::string& primitive) {
    std::vector<Vertex> vertices;
    std::vector<std::uint32_t> indices;

    if (primitive == "cube") {
        Primitives::generateCube(vertices, indices);
    } else if (primitive == "sphere") {
        Primitives::generateSphere(1.0f, 48, 28, vertices, indices);
    } else if (primitive == "plane") {
        Primitives::generatePlane(1.0f, 1, vertices, indices);
    } else if (primitive == "cylinder") {
        Primitives::generateCylinder(0.5f, 1.0f, 40, vertices, indices);
    } else if (primitive == "cone") {
        Primitives::generateCone(0.5f, 1.0f, 40, vertices, indices);
    } else if (primitive == "torus") {
        Primitives::generateTorus(0.5f, 0.1f, 64, 24, vertices, indices);
    }

    auto mesh = std::make_shared<Mesh>();
    mesh->setup(vertices, indices);
    return mesh;
}

std::shared_ptr<Entity> DemoApp::addEntity(const std::string& name,
                                           const std::shared_ptr<Mesh>& mesh,
                                           const std::shared_ptr<Material>& material,
                                           const glm::vec3& position,
                                           const glm::vec3& scale,
                                           Node* parent) {
    auto entity = std::make_shared<Entity>(name, mesh, material);
    entity->transform().position = position;
    entity->transform().scale = scale;
    Node* target = parent ? parent : &m_scene.getRoot();
    target->addChild(entity);
    return entity;
}

void DemoApp::buildScene() {
    // --- Podloze ---
    auto ground = addEntity("Ground", m_planeMesh, m_groundMaterial,
                            glm::vec3(0.0f, -1.2f, 0.0f),
                            glm::vec3(38.0f, 1.0f, 38.0f));

    // --- Slonce + swiatlo punktowe ---
    auto sun = addEntity("Sun", m_sphereMesh, m_sunMaterial,
                         glm::vec3(0.0f, 3.5f, 0.0f),
                         glm::vec3(1.15f));
    auto* sunLight = sun->addChild(std::make_shared<LightNode>(
        "SunLight", Light::point(glm::vec3(1.0f, 0.72f, 0.38f), 3.2f, 30.0f)));
    (void)sunLight;

    // --- Swiatlo kierunkowe (ksiezycowe) ---
    auto* moonLight = m_scene.getRoot().addChild(std::make_shared<LightNode>(
        "MoonLight", Light::directional(glm::vec3(-0.45f, -1.0f, -0.35f),
                                        glm::vec3(0.55f, 0.68f, 1.0f), 0.35f)));
    moonLight->transform().rotation = glm::vec3(0.0f);

    // --- Swiatlo reflektorowe nad scena ---
    auto* spotLight = m_scene.getRoot().addChild(std::make_shared<LightNode>(
        "StageSpot", Light::spot(glm::vec3(0.0f, -1.0f, 0.0f),
                                 glm::vec3(0.72f, 0.86f, 1.0f), 1.6f, 38.0f,
                                 16.0f, 30.0f)));
    spotLight->transform().position = glm::vec3(0.0f, 9.5f, 8.5f);
    spotLight->transform().rotation = glm::vec3(45.0f, 0.0f, 0.0f);

    // --- Planety (hierarchia: pivot -> planeta, ksiezyc jako dziecko) ---
    auto mercuryOrbit = std::make_shared<OrbitingNode>("MercuryOrbit", 42.0f);
    mercuryOrbit->transform().position = glm::vec3(0.0f, 3.5f, 0.0f);
    m_scene.getRoot().addChild(mercuryOrbit);
    addEntity("Mercury", m_sphereMesh, m_rockMaterial,
              glm::vec3(3.2f, 0.0f, 0.0f), glm::vec3(0.32f), mercuryOrbit.get());

    auto venusOrbit = std::make_shared<OrbitingNode>("VenusOrbit", 27.0f);
    venusOrbit->transform().position = glm::vec3(0.0f, 3.5f, 0.0f);
    m_scene.getRoot().addChild(venusOrbit);
    auto venusMaterial = tintedTextureMaterial(m_planetTexture,
                                               glm::vec4(1.0f, 0.66f, 0.38f, 1.0f),
                                               54.0f, 0.3f);
    addEntity("Venus", m_sphereMesh, venusMaterial,
              glm::vec3(4.4f, 0.0f, 0.0f), glm::vec3(0.5f), venusOrbit.get());

    auto earthOrbit = std::make_shared<OrbitingNode>("EarthOrbit", 17.0f);
    earthOrbit->transform().position = glm::vec3(0.0f, 3.5f, 0.0f);
    m_scene.getRoot().addChild(earthOrbit);

    auto earthSystem = std::make_shared<Node>("EarthSystem");
    earthSystem->transform().position = glm::vec3(5.9f, 0.0f, 0.0f);
    earthOrbit->addChild(earthSystem);
    addEntity("Earth", m_sphereMesh, m_planetMaterial,
              glm::vec3(0.0f), glm::vec3(0.62f), earthSystem.get());

    auto moonOrbit = std::make_shared<OrbitingNode>("MoonOrbit", 110.0f);
    earthSystem->addChild(moonOrbit);
    addEntity("Moon", m_sphereMesh, m_moonMaterial,
              glm::vec3(1.25f, 0.0f, 0.0f), glm::vec3(0.18f), moonOrbit.get());

    auto marsOrbit = std::make_shared<OrbitingNode>("MarsOrbit", 12.0f);
    marsOrbit->transform().position = glm::vec3(0.0f, 3.5f, 0.0f);
    m_scene.getRoot().addChild(marsOrbit);

    auto marsSystem = std::make_shared<Node>("MarsSystem");
    marsSystem->transform().position = glm::vec3(7.4f, 0.0f, 0.0f);
    marsOrbit->addChild(marsSystem);
    auto mars = addEntity("Mars", m_sphereMesh, m_marsMaterial,
                          glm::vec3(0.0f), glm::vec3(0.45f), marsSystem.get());

    auto ringSpin = std::make_shared<OrbitingNode>("MarsRingSpin", 36.0f);
    mars->addChild(ringSpin);
    auto ring = addEntity("MarsRing", m_torusMesh, m_ringMaterial,
                          glm::vec3(0.0f), glm::vec3(2.2f), ringSpin.get());
    ring->transform().rotation.x = 8.0f;

    // --- Stanowisko z prymitywami ---
    auto cubeOrbit = std::make_shared<OrbitingNode>("CubeOrbit", 30.0f);
    cubeOrbit->transform().position = glm::vec3(-5.0f, -0.1f, 4.2f);
    m_scene.getRoot().addChild(cubeOrbit);
    auto cube = addEntity("TexturedCube", m_cubeMesh, m_crateMaterial,
                          glm::vec3(0.0f), glm::vec3(1.5f), cubeOrbit.get());
    addEntity("CubeChild", m_cubeMesh, m_metalMaterial,
              glm::vec3(0.9f, 0.9f, 0.0f), glm::vec3(0.3f), cube.get());

    addEntity("Pedestal", m_cylinderMesh, m_metalMaterial,
              glm::vec3(4.8f, -0.4f, 4.5f), glm::vec3(1.7f, 1.6f, 1.7f));
    addEntity("ConeTop", m_coneMesh, m_ringMaterial,
              glm::vec3(4.8f, 1.05f, 4.5f), glm::vec3(1.7f, 1.3f, 1.7f));

    auto torusOrbit = std::make_shared<OrbitingNode>("TorusOrbit", 38.0f);
    torusOrbit->transform().position = glm::vec3(4.6f, 3.4f, -4.6f);
    m_scene.getRoot().addChild(torusOrbit);
    auto torus = addEntity("NeonTorus", m_torusMesh, m_emissiveRingMaterial,
                           glm::vec3(0.0f), glm::vec3(1.9f), torusOrbit.get());
    torus->transform().rotation.x = 26.0f;
    torus->addChild(std::make_shared<LightNode>(
        "TorusLight", Light::point(glm::vec3(0.15f, 0.85f, 1.0f), 2.0f, 9.0f)));

    (void)ground;
}

void DemoApp::handleInput(float deltaTime) {
    Input& input = getInput();
    Renderer& renderer = getRenderer();
    RenderSettings& settings = renderer.settings();

    if (input.wasKeyPressed(GLFW_KEY_TAB)) {
        input.toggleCursorCapture();
    }
    if (input.wasKeyPressed(GLFW_KEY_L)) {
        settings.lighting = !settings.lighting;
    }
    if (input.wasKeyPressed(GLFW_KEY_F)) {
        settings.flatShading = !settings.flatShading;
    }
    if (input.wasKeyPressed(GLFW_KEY_T)) {
        settings.textures = !settings.textures;
    }
    if (input.wasKeyPressed(GLFW_KEY_V)) {
        getWindow().toggleVSync();
    }
    if (input.wasKeyPressed(GLFW_KEY_O)) {
        getTime().cycleFPSLimit();
    }
    if (input.wasKeyPressed(GLFW_KEY_H)) {
        m_hudVisible = !m_hudVisible;
    }
    if (input.wasKeyPressed(GLFW_KEY_P)) {
        m_paused = !m_paused;
    }
    if (input.wasKeyPressed(GLFW_KEY_G)) {
        settings.fog = !settings.fog;
    }
    if (input.wasKeyPressed(GLFW_KEY_C)) {
        settings.cullFace = !settings.cullFace;
    }
    if (input.wasKeyPressed(GLFW_KEY_X)) {
        settings.wireframe = !settings.wireframe;
    }
    if (input.wasKeyPressed(GLFW_KEY_R)) {
        m_camera.reset(glm::vec3(0.0f, 6.0f, 19.0f), -90.0f, -10.0f);
        m_camera.lookAt(glm::vec3(0.0f, 2.8f, 0.0f));
    }
    if (input.wasKeyPressed(GLFW_KEY_1)) {
        m_camera.reset(glm::vec3(0.0f, 6.0f, 19.0f), -90.0f, -10.0f);
        m_camera.lookAt(glm::vec3(0.0f, 2.8f, 0.0f));
    }
    if (input.wasKeyPressed(GLFW_KEY_2)) {
        m_camera.reset(glm::vec3(10.5f, 5.5f, 10.5f), -90.0f, -10.0f);
        m_camera.lookAt(glm::vec3(0.0f, 3.2f, 0.0f));
    }
    if (input.wasKeyPressed(GLFW_KEY_3)) {
        m_camera.reset(glm::vec3(0.0f, 22.0f, 0.05f), -90.0f, -89.0f);
        m_camera.lookAt(glm::vec3(0.0f, 0.0f, 0.0f));
    }

    const bool sprint = input.isKeyDown(GLFW_KEY_LEFT_SHIFT) ||
                        input.isKeyDown(GLFW_KEY_RIGHT_SHIFT);
    m_camera.processKeyboard(input.isKeyDown(GLFW_KEY_W),
                             input.isKeyDown(GLFW_KEY_S),
                             input.isKeyDown(GLFW_KEY_A),
                             input.isKeyDown(GLFW_KEY_D),
                             input.isKeyDown(GLFW_KEY_E),
                             input.isKeyDown(GLFW_KEY_Q),
                             deltaTime,
                             sprint ? 3.0f : 1.0f);

    if (input.isCursorCaptured()) {
        const glm::vec2 mouseDelta = input.getMouseDelta();
        if (mouseDelta.x != 0.0f || mouseDelta.y != 0.0f) {
            m_camera.processMouseMovement(mouseDelta.x, mouseDelta.y);
        }
    }

    if (input.getScrollDelta() != 0.0f) {
        m_camera.processMouseScroll(input.getScrollDelta());
    }
}

void DemoApp::onUpdate(float deltaTime) {
    handleInput(deltaTime);
    if (!m_paused) {
        m_animationTime += deltaTime;
        m_scene.update(deltaTime);
    }
}

void DemoApp::drawHud() {
    if (!m_hudVisible || !m_hudInitialized) {
        return;
    }

    const RenderSettings& settings = getRenderer().settings();
    const int width = getWindow().getWidth();
    const int height = getWindow().getHeight();

    std::ostringstream status;
    status << "FPS: " << static_cast<int>(getTime().getFPS())
           << "  |  VSync: " << (getWindow().isVSyncEnabled() ? "ON" : "OFF")
           << "  |  Limit: " << (getTime().getFPSLimit() == 0
                                     ? std::string("OFF")
                                     : std::to_string(getTime().getFPSLimit()) + " FPS")
           << "  |  " << width << "x" << height;

    std::ostringstream toggles;
    toggles << "L oswietlenie: " << (settings.lighting ? "ON" : "OFF")
            << "   F cieniowanie: " << (settings.flatShading ? "PLASKIE" : "GLADKIE")
            << "   T tekstury: " << (settings.textures ? "ON" : "OFF");

    std::ostringstream extras;
    extras << "G mgla: " << (settings.fog ? "ON" : "OFF")
           << "   C culling: " << (settings.cullFace ? "ON" : "OFF")
           << "   X wireframe: " << (settings.wireframe ? "ON" : "OFF")
           << "   P pauza: " << (m_paused ? "ON" : "OFF");

    const std::string title = "SILNIK 3D - DEMO TECHNOLOGICZNE";
    const std::vector<std::string> lines = {
        status.str(),
        "Kamera: WASD + Q/E | Shift sprint | Mysz rozgladanie | Scroll FOV",
        "Tab kursor | R reset | 1/2/3 widoki | H HUD | V V-Sync | O limit FPS",
        toggles.str(),
        extras.str()
    };

    const float scale = 1.55f;
    const float lineHeight = Hud::getLineHeight(scale) + 2.0f;
    float panelWidth = Hud::measureTextWidth(title, 2.05f);
    for (const std::string& line : lines) {
        panelWidth = std::max(panelWidth, Hud::measureTextWidth(line, scale));
    }
    const float panelHeight = lineHeight * static_cast<float>(lines.size()) + 54.0f;

    m_hud.beginFrame(width, height);
    m_hud.drawRect(10.0f, 10.0f, panelWidth + 28.0f, panelHeight + 10.0f,
                   glm::vec4(0.02f, 0.03f, 0.05f, 0.62f));
    m_hud.drawText(title, 22.0f, 20.0f, 2.05f, glm::vec4(1.0f, 0.82f, 0.3f, 1.0f));

    float y = 52.0f;
    for (const std::string& line : lines) {
        m_hud.drawText(line, 22.0f, y, scale, glm::vec4(0.84f, 0.89f, 0.96f, 1.0f));
        y += lineHeight;
    }
    m_hud.endFrame();
}

void DemoApp::onRender() {
    getRenderer().render(m_scene, m_camera);
    drawHud();
}

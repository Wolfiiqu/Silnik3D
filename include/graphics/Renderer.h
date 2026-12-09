#pragma once

#include "graphics/Light.h"
#include "graphics/Shader.h"

#include <glm/glm.hpp>

#include <vector>

class Scene;
class Camera;
class Entity;

// Przelaczniki jakosci/efektow sterowane z dema.
struct RenderSettings {
    bool lighting = true;
    bool flatShading = false;
    bool textures = true;
    bool wireframe = false;
    bool cullFace = true;
    bool fog = false;

    float ambientStrength = 0.16f;
    glm::vec3 clearColor{0.035f, 0.045f, 0.065f};
    glm::vec3 fogColor{0.035f, 0.045f, 0.065f};
    float fogStart = 18.0f;
    float fogEnd = 60.0f;
};

// Renderer zbiera obiekty i swiatla ze sceny, a nastepnie rysuje je
// w jednym przebiegu shaderem Blinn-Phong.
class Renderer {
public:
    static constexpr int kMaxPointLights = 8;
    static constexpr int kMaxSpotLights = 4;

    Renderer();
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    bool initialize();
    void shutdown();

    void setViewport(int width, int height);
    void render(const Scene& scene, const Camera& camera);

    // Uzywane przez Entity/LightNode podczas przechodzenia sceny.
    void submit(const Entity& entity, const glm::mat4& worldMatrix);
    void submitLight(const Light& light, const glm::mat4& worldMatrix);

    RenderSettings& settings() { return m_settings; }
    const RenderSettings& settings() const { return m_settings; }

    const char* getBackendName() const { return "OpenGL 3.3 Core / GLSL 330"; }

private:
    struct DrawItem {
        const Entity* entity = nullptr;
        glm::mat4 model{1.0f};
    };

    struct PendingLight {
        Light light;
        glm::mat4 world{1.0f};
    };

    void clearFrameData();
    void uploadLights(const Camera& camera);
    void drawQueue(const Camera& camera);

    Shader m_shader;
    RenderSettings m_settings;
    std::vector<DrawItem> m_drawQueue;
    std::vector<PendingLight> m_lights;
    int m_viewportWidth = 1;
    int m_viewportHeight = 1;
};

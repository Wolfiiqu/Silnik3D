#include "graphics/Renderer.h"

#include "graphics/Camera.h"
#include "graphics/Material.h"
#include "graphics/Mesh.h"
#include "graphics/Texture.h"
#include "scene/Entity.h"
#include "scene/Scene.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <string>

namespace {
const char* kVertexShader = R"GLSL(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;

out vec3 vFragPos;
out vec3 vNormal;
out vec2 vTexCoord;

void main() {
    vec4 worldPosition = uModel * vec4(aPos, 1.0);
    vFragPos = worldPosition.xyz;
    vNormal = uNormalMatrix * aNormal;
    vTexCoord = aTexCoord;
    gl_Position = uProjection * uView * worldPosition;
}
)GLSL";

const char* kFragmentShader = R"GLSL(
#version 330 core
in vec3 vFragPos;
in vec3 vNormal;
in vec2 vTexCoord;

out vec4 FragColor;

uniform vec3  uViewPos;
uniform vec4  uBaseColor;
uniform vec3  uSpecularColor;
uniform float uShininess;
uniform float uSpecularStrength;
uniform vec3  uEmissive;
uniform float uEmissiveStrength;
uniform vec2  uUVScale;
uniform bool  uUseTexture;
uniform sampler2D uTexture;

uniform bool  uLightingEnabled;
uniform bool  uFlatShading;
uniform float uAmbientStrength;

uniform bool  uFogEnabled;
uniform vec3  uFogColor;
uniform float uFogStart;
uniform float uFogEnd;

struct DirLight {
    vec3 direction;
    vec3 color;
    float intensity;
};

struct PointLight {
    vec3 position;
    vec3 color;
    float intensity;
    float range;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    vec3 color;
    float intensity;
    float range;
    float innerCutoff;
    float outerCutoff;
};

uniform DirLight uDirLight;
uniform int uPointLightCount;
uniform PointLight uPointLights[8];
uniform int uSpotLightCount;
uniform SpotLight uSpotLights[4];

float attenuationAt(vec3 lightPosition, float range) {
    float distance = length(lightPosition - vFragPos);
    float attenuation = 1.0 / (1.0 + 0.14 * distance + 0.07 * distance * distance);
    float window = clamp(1.0 - (distance * distance) / max(range * range, 0.0001), 0.0, 1.0);
    return attenuation * window;
}

vec3 blinnPhong(vec3 normal, vec3 lightDirection, vec3 viewDirection,
                vec3 base, vec3 lightColor, float intensity) {
    float diffuseFactor = max(dot(normal, lightDirection), 0.0);
    vec3 halfway = normalize(lightDirection + viewDirection);
    float specularFactor = pow(max(dot(normal, halfway), 0.0), max(uShininess, 1.0));
    vec3 diffuse = base * diffuseFactor;
    vec3 specular = uSpecularColor * specularFactor * uSpecularStrength;
    return (diffuse + specular) * lightColor * intensity;
}

void main() {
    vec3 base = uBaseColor.rgb;
    float alpha = uBaseColor.a;

    if (uUseTexture) {
        base *= texture(uTexture, vTexCoord * uUVScale).rgb;
    }

    vec3 normal = normalize(vNormal);
    if (uFlatShading) {
        vec3 faceNormal = normalize(cross(dFdx(vFragPos), dFdy(vFragPos)));
        if (dot(faceNormal, normal) < 0.0) {
            faceNormal = -faceNormal;
        }
        normal = faceNormal;
    }

    vec3 result = base;

    if (uLightingEnabled) {
        vec3 viewDirection = normalize(uViewPos - vFragPos);
        result = base * uAmbientStrength;

        vec3 dirLightDirection = normalize(-uDirLight.direction);
        result += blinnPhong(normal, dirLightDirection, viewDirection,
                             base, uDirLight.color, uDirLight.intensity);

        for (int i = 0; i < uPointLightCount; ++i) {
            vec3 lightDirection = normalize(uPointLights[i].position - vFragPos);
            float attenuation = attenuationAt(uPointLights[i].position, uPointLights[i].range);
            result += blinnPhong(normal, lightDirection, viewDirection,
                                 base, uPointLights[i].color,
                                 uPointLights[i].intensity * attenuation);
        }

        for (int i = 0; i < uSpotLightCount; ++i) {
            vec3 lightDirection = normalize(uSpotLights[i].position - vFragPos);
            float theta = dot(lightDirection, normalize(-uSpotLights[i].direction));
            float epsilon = max(uSpotLights[i].innerCutoff - uSpotLights[i].outerCutoff, 0.0001);
            float spotFactor = clamp((theta - uSpotLights[i].outerCutoff) / epsilon, 0.0, 1.0);
            spotFactor = smoothstep(0.0, 1.0, spotFactor);
            float attenuation = attenuationAt(uSpotLights[i].position, uSpotLights[i].range);
            result += blinnPhong(normal, lightDirection, viewDirection,
                                 base, uSpotLights[i].color,
                                 uSpotLights[i].intensity * attenuation * spotFactor);
        }
    }

    result += uEmissive * uEmissiveStrength;

    if (uFogEnabled) {
        float distance = length(uViewPos - vFragPos);
        float fogFactor = clamp((distance - uFogStart) / max(uFogEnd - uFogStart, 0.0001), 0.0, 1.0);
        result = mix(result, uFogColor, fogFactor);
    }

    FragColor = vec4(result, alpha);
}
)GLSL";
} // namespace

Renderer::Renderer() = default;
Renderer::~Renderer() = default;

bool Renderer::initialize() {
    if (!m_shader.loadFromSource(kVertexShader, kFragmentShader)) {
        std::cerr << "[Renderer] Nie udalo sie utworzyc shadera sceny.\n";
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_MULTISAMPLE);
    glFrontFace(GL_CCW);
    return true;
}

void Renderer::shutdown() {
    m_drawQueue.clear();
    m_lights.clear();
}

void Renderer::setViewport(int width, int height) {
    m_viewportWidth = std::max(1, width);
    m_viewportHeight = std::max(1, height);
    glViewport(0, 0, m_viewportWidth, m_viewportHeight);
}

void Renderer::submit(const Entity& entity, const glm::mat4& worldMatrix) {
    m_drawQueue.push_back({&entity, worldMatrix});
}

void Renderer::submitLight(const Light& light, const glm::mat4& worldMatrix) {
    m_lights.push_back({light, worldMatrix});
}

void Renderer::clearFrameData() {
    m_drawQueue.clear();
    m_lights.clear();
}

void Renderer::render(const Scene& scene, const Camera& camera) {
    clearFrameData();
    scene.render(*this);

    glViewport(0, 0, m_viewportWidth, m_viewportHeight);
    glClearColor(m_settings.clearColor.r, m_settings.clearColor.g, m_settings.clearColor.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (m_settings.cullFace) {
        glEnable(GL_CULL_FACE);
    } else {
        glDisable(GL_CULL_FACE);
    }

    glPolygonMode(GL_FRONT_AND_BACK, m_settings.wireframe ? GL_LINE : GL_FILL);
    glEnable(GL_DEPTH_TEST);

    drawQueue(camera);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBindVertexArray(0);
}

void Renderer::uploadLights(const Camera& camera) {
    m_shader.setVec3("uViewPos", camera.getPosition());
    m_shader.setBool("uLightingEnabled", m_settings.lighting);
    m_shader.setBool("uFlatShading", m_settings.flatShading);
    m_shader.setFloat("uAmbientStrength", m_settings.ambientStrength);

    m_shader.setBool("uFogEnabled", m_settings.fog);
    m_shader.setVec3("uFogColor", m_settings.fogColor);
    m_shader.setFloat("uFogStart", m_settings.fogStart);
    m_shader.setFloat("uFogEnd", m_settings.fogEnd);

    Light directional = Light::directional(glm::vec3(-0.45f, -1.0f, -0.35f),
                                           glm::vec3(1.0f, 0.96f, 0.9f), 0.55f);

    std::vector<Light> pointLights;
    std::vector<glm::vec3> pointPositions;
    std::vector<Light> spotLights;
    std::vector<glm::vec3> spotPositions;
    std::vector<glm::vec3> spotDirections;

    for (const PendingLight& pending : m_lights) {
        const glm::mat4& world = pending.world;
        const glm::vec3 position = glm::vec3(world[3]);
        const glm::vec3 direction = glm::normalize(glm::mat3(world) * pending.light.direction);

        switch (pending.light.type) {
            case LightType::Directional:
                directional.direction = direction;
                directional.color = pending.light.color;
                directional.intensity = pending.light.intensity;
                break;
            case LightType::Point:
                if (static_cast<int>(pointLights.size()) < kMaxPointLights) {
                    pointLights.push_back(pending.light);
                    pointPositions.push_back(position);
                }
                break;
            case LightType::Spot:
                if (static_cast<int>(spotLights.size()) < kMaxSpotLights) {
                    spotLights.push_back(pending.light);
                    spotPositions.push_back(position);
                    spotDirections.push_back(direction);
                }
                break;
        }
    }

    m_shader.setVec3("uDirLight.direction", directional.direction);
    m_shader.setVec3("uDirLight.color", directional.color);
    m_shader.setFloat("uDirLight.intensity", directional.intensity);

    const int pointCount = static_cast<int>(pointLights.size());
    m_shader.setInt("uPointLightCount", pointCount);
    for (int i = 0; i < pointCount; ++i) {
        const std::string prefix = "uPointLights[" + std::to_string(i) + "].";
        m_shader.setVec3(prefix + "position", pointPositions[i]);
        m_shader.setVec3(prefix + "color", pointLights[i].color);
        m_shader.setFloat(prefix + "intensity", pointLights[i].intensity);
        m_shader.setFloat(prefix + "range", pointLights[i].range);
    }

    const int spotCount = static_cast<int>(spotLights.size());
    m_shader.setInt("uSpotLightCount", spotCount);
    for (int i = 0; i < spotCount; ++i) {
        const std::string prefix = "uSpotLights[" + std::to_string(i) + "].";
        m_shader.setVec3(prefix + "position", spotPositions[i]);
        m_shader.setVec3(prefix + "direction", spotDirections[i]);
        m_shader.setVec3(prefix + "color", spotLights[i].color);
        m_shader.setFloat(prefix + "intensity", spotLights[i].intensity);
        m_shader.setFloat(prefix + "range", spotLights[i].range);
        m_shader.setFloat(prefix + "innerCutoff",
                          std::cos(glm::radians(spotLights[i].innerCutoff)));
        m_shader.setFloat(prefix + "outerCutoff",
                          std::cos(glm::radians(spotLights[i].outerCutoff)));
    }
}

void Renderer::drawQueue(const Camera& camera) {
    m_shader.use();
    m_shader.setInt("uTexture", 0);

    const float aspect = static_cast<float>(m_viewportWidth) / static_cast<float>(m_viewportHeight);
    const glm::mat4 view = camera.getViewMatrix();
    const glm::mat4 projection = camera.getProjectionMatrix(aspect);
    m_shader.setMat4("uView", view);
    m_shader.setMat4("uProjection", projection);
    uploadLights(camera);

    for (const DrawItem& item : m_drawQueue) {
        if (!item.entity) {
            continue;
        }
        const Material& material = item.entity->getMaterial();
        const Mesh& mesh = item.entity->getMesh();
        if (!mesh.isValid()) {
            continue;
        }

        const glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(item.model)));
        m_shader.setMat4("uModel", item.model);
        m_shader.setMat3("uNormalMatrix", normalMatrix);

        m_shader.setVec4("uBaseColor", material.baseColor);
        m_shader.setVec3("uSpecularColor", material.specularColor);
        m_shader.setFloat("uShininess", material.shininess);
        m_shader.setFloat("uSpecularStrength", material.specularStrength);
        m_shader.setVec3("uEmissive", material.emissive);
        m_shader.setFloat("uEmissiveStrength", material.emissiveStrength);
        m_shader.setVec2("uUVScale", material.uvScale);

        const bool useTexture = m_settings.textures && material.texture && material.texture->isValid();
        m_shader.setBool("uUseTexture", useTexture);
        if (useTexture) {
            material.texture->bind(0);
        }

        mesh.draw();
    }

    glBindTexture(GL_TEXTURE_2D, 0);
}

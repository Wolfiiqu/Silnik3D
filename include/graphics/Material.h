#pragma once

#include "graphics/Texture.h"

#include <glm/glm.hpp>

#include <memory>
#include <string>

// Parametry powierzchni obiektu (model oswietlenia Blinn-Phong).
class Material {
public:
    std::string name = "Material";

    glm::vec4 baseColor{1.0f, 1.0f, 1.0f, 1.0f};
    glm::vec3 specularColor{1.0f};
    float shininess = 32.0f;
    float specularStrength = 0.5f;

    glm::vec3 emissive{0.0f};
    float emissiveStrength = 0.0f;

    std::shared_ptr<Texture> texture;
    glm::vec2 uvScale{1.0f, 1.0f};

    Material() = default;
    explicit Material(const glm::vec4& color) : baseColor(color) {}

    static std::shared_ptr<Material> create(const glm::vec4& color,
                                           float shininess = 32.0f,
                                           float specularStrength = 0.5f) {
        auto material = std::make_shared<Material>(color);
        material->shininess = shininess;
        material->specularStrength = specularStrength;
        return material;
    }

    static std::shared_ptr<Material> createTextured(const std::shared_ptr<Texture>& texture,
                                                    float shininess = 32.0f,
                                                    float specularStrength = 0.4f,
                                                    const glm::vec2& uvScale = glm::vec2(1.0f)) {
        auto material = std::make_shared<Material>();
        material->texture = texture;
        material->shininess = shininess;
        material->specularStrength = specularStrength;
        material->uvScale = uvScale;
        return material;
    }
};

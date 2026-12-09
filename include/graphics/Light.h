#pragma once

#include <glm/glm.hpp>

#include <string>

enum class LightType {
    Directional,
    Point,
    Spot
};

// Dane pojedynczego swiatla. Pozycja/kierunek sa wyliczane z transformacji
// LightNode, wiec sam Light jest tylko "opisem" swiatla.
class Light {
public:
    LightType type = LightType::Point;
    glm::vec3 color{1.0f};
    float intensity = 1.0f;
    float range = 15.0f;

    // Dla Directional/Spot: lokalny kierunek swiecenia.
    glm::vec3 direction{0.0f, -1.0f, 0.0f};

    // Dla Spot: katy stozka w stopniach.
    float innerCutoff = 15.0f;
    float outerCutoff = 25.0f;

    Light() = default;

    static Light directional(const glm::vec3& direction = glm::vec3(-0.4f, -1.0f, -0.3f),
                             const glm::vec3& color = glm::vec3(1.0f),
                             float intensity = 1.0f) {
        Light light;
        light.type = LightType::Directional;
        light.direction = direction;
        light.color = color;
        light.intensity = intensity;
        return light;
    }

    static Light point(const glm::vec3& color = glm::vec3(1.0f),
                       float intensity = 1.0f,
                       float range = 15.0f) {
        Light light;
        light.type = LightType::Point;
        light.color = color;
        light.intensity = intensity;
        light.range = range;
        return light;
    }

    static Light spot(const glm::vec3& direction = glm::vec3(0.0f, -1.0f, 0.0f),
                      const glm::vec3& color = glm::vec3(1.0f),
                      float intensity = 1.0f,
                      float range = 20.0f,
                      float innerCutoff = 15.0f,
                      float outerCutoff = 25.0f) {
        Light light;
        light.type = LightType::Spot;
        light.direction = direction;
        light.color = color;
        light.intensity = intensity;
        light.range = range;
        light.innerCutoff = innerCutoff;
        light.outerCutoff = outerCutoff;
        return light;
    }
};

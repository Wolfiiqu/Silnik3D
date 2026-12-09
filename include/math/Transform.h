#pragma once

#include <glm/glm.hpp>

// Transformacja geometryczna obiektu w przestrzeni 3D.
// Kolejnosc skladania macierzy: T * Rz * Ry * Rx * S.
class Transform {
public:
    glm::vec3 position{0.0f, 0.0f, 0.0f};
    glm::vec3 rotation{0.0f, 0.0f, 0.0f}; // katy Eulera w stopniach (X, Y, Z)
    glm::vec3 scale{1.0f, 1.0f, 1.0f};

    Transform() = default;
    Transform(const glm::vec3& position, const glm::vec3& rotation = glm::vec3(0.0f),
              const glm::vec3& scale = glm::vec3(1.0f));

    glm::mat4 getLocalMatrix() const;
    glm::mat4 getRotationMatrix() const;

    glm::vec3 getForward() const; // lokalne -Z
    glm::vec3 getRight() const;   // lokalne +X
    glm::vec3 getUp() const;      // lokalne +Y

    void translate(const glm::vec3& offset);
    void rotate(const glm::vec3& degrees);
    void scaleBy(const glm::vec3& factor);

    void setPosition(const glm::vec3& value);
    void setRotation(const glm::vec3& degrees);
    void setScale(const glm::vec3& value);
    void setScale(float uniformScale);

    void reset();
};

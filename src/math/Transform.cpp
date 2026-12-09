#include "math/Transform.h"

#include <glm/gtc/matrix_transform.hpp>

Transform::Transform(const glm::vec3& position, const glm::vec3& rotation, const glm::vec3& scale)
    : position(position), rotation(rotation), scale(scale) {}

glm::mat4 Transform::getLocalMatrix() const {
    glm::mat4 model(1.0f);
    model = glm::translate(model, position);
    model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::scale(model, scale);
    return model;
}

glm::mat4 Transform::getRotationMatrix() const {
    glm::mat4 model(1.0f);
    model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    return model;
}

glm::vec3 Transform::getForward() const {
    return glm::normalize(glm::mat3(getRotationMatrix()) * glm::vec3(0.0f, 0.0f, -1.0f));
}

glm::vec3 Transform::getRight() const {
    return glm::normalize(glm::mat3(getRotationMatrix()) * glm::vec3(1.0f, 0.0f, 0.0f));
}

glm::vec3 Transform::getUp() const {
    return glm::normalize(glm::mat3(getRotationMatrix()) * glm::vec3(0.0f, 1.0f, 0.0f));
}

void Transform::translate(const glm::vec3& offset) {
    position += offset;
}

void Transform::rotate(const glm::vec3& degrees) {
    rotation += degrees;
}

void Transform::scaleBy(const glm::vec3& factor) {
    scale *= factor;
}

void Transform::setPosition(const glm::vec3& value) {
    position = value;
}

void Transform::setRotation(const glm::vec3& degrees) {
    rotation = degrees;
}

void Transform::setScale(const glm::vec3& value) {
    scale = value;
}

void Transform::setScale(float uniformScale) {
    scale = glm::vec3(uniformScale);
}

void Transform::reset() {
    position = glm::vec3(0.0f);
    rotation = glm::vec3(0.0f);
    scale = glm::vec3(1.0f);
}

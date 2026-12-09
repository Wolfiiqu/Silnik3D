#include "graphics/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

Camera::Camera(const glm::vec3& position, float yaw, float pitch)
    : m_position(position),
      m_front(glm::vec3(0.0f, 0.0f, -1.0f)),
      m_up(glm::vec3(0.0f, 1.0f, 0.0f)),
      m_right(glm::vec3(1.0f, 0.0f, 0.0f)),
      m_worldUp(glm::vec3(0.0f, 1.0f, 0.0f)),
      m_yaw(yaw),
      m_pitch(pitch) {
    updateVectors();
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(m_position, m_position + m_front, m_up);
}

glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const {
    return glm::perspective(glm::radians(m_fov), std::max(aspectRatio, 0.01f), m_nearPlane, m_farPlane);
}

void Camera::processKeyboard(bool forward, bool backward, bool left, bool right,
                             bool up, bool down, float deltaTime, float speedMultiplier) {
    const float velocity = m_movementSpeed * speedMultiplier * deltaTime;
    if (forward) {
        m_position += m_front * velocity;
    }
    if (backward) {
        m_position -= m_front * velocity;
    }
    if (right) {
        m_position += m_right * velocity;
    }
    if (left) {
        m_position -= m_right * velocity;
    }
    if (up) {
        m_position += m_worldUp * velocity;
    }
    if (down) {
        m_position -= m_worldUp * velocity;
    }
}

void Camera::processMouseMovement(float dx, float dy, bool constrainPitch) {
    m_yaw += dx * m_mouseSensitivity;
    m_pitch -= dy * m_mouseSensitivity;

    if (constrainPitch) {
        m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);
    }
    updateVectors();
}

void Camera::processMouseScroll(float yoffset) {
    m_fov -= yoffset * 2.0f;
    m_fov = std::clamp(m_fov, 20.0f, 90.0f);
}

void Camera::lookAt(const glm::vec3& target) {
    const glm::vec3 direction = glm::normalize(target - m_position);
    m_pitch = glm::degrees(std::asin(std::clamp(direction.y, -1.0f, 1.0f)));
    m_yaw = glm::degrees(std::atan2(direction.z, direction.x));
    updateVectors();
}

void Camera::reset(const glm::vec3& position, float yaw, float pitch) {
    m_position = position;
    m_yaw = yaw;
    m_pitch = pitch;
    m_fov = 55.0f;
    updateVectors();
}

void Camera::setMovementSpeed(float speed) {
    m_movementSpeed = std::max(0.1f, speed);
}

void Camera::setFOV(float degrees) {
    m_fov = std::clamp(degrees, 20.0f, 90.0f);
}

void Camera::setClipPlanes(float nearPlane, float farPlane) {
    m_nearPlane = nearPlane;
    m_farPlane = farPlane;
}

void Camera::updateVectors() {
    glm::vec3 front;
    front.x = std::cos(glm::radians(m_yaw)) * std::cos(glm::radians(m_pitch));
    front.y = std::sin(glm::radians(m_pitch));
    front.z = std::sin(glm::radians(m_yaw)) * std::cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}

#include "graphics/Camera.h"
#include <glm/gtc/matrix_transform.hpp>

Camera::Camera(glm::vec3 position)
    : m_position(position),
      m_front(glm::vec3(0.0f, 0.0f, -1.0f)),
      m_up(glm::vec3(0.0f, 1.0f, 0.0f)),
      m_right(glm::vec3(1.0f, 0.0f, 0.0f)),
      m_worldUp(glm::vec3(0.0f, 1.0f, 0.0f)),
      m_yaw(-90.0f), m_pitch(0.0f),
      m_movementSpeed(5.0f), m_mouseSensitivity(0.1f), m_zoom(45.0f)
{
    updateCameraVectors();
}

glm::mat4 Camera::getViewMatrix() const {
    return glm::lookAt(m_position, m_position + m_front, m_up);
}

glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const {
    return glm::perspective(glm::radians(m_zoom), aspectRatio, 0.1f, 100.0f);
}

void Camera::moveForward(float deltaTime) { m_position += m_front * m_movementSpeed * deltaTime; }
void Camera::moveBackward(float deltaTime) { m_position -= m_front * m_movementSpeed * deltaTime; }
void Camera::moveLeft(float deltaTime) { m_position -= m_right * m_movementSpeed * deltaTime; }
void Camera::moveRight(float deltaTime) { m_position += m_right * m_movementSpeed * deltaTime; }

void Camera::processMouseMovement(float xoffset, float yoffset, bool constrainPitch) {
    xoffset *= m_mouseSensitivity;
    yoffset *= m_mouseSensitivity;

    m_yaw += xoffset;
    m_pitch += yoffset;

    if (constrainPitch) {
        if (m_pitch > 89.0f) m_pitch = 89.0f;
        if (m_pitch < -89.0f) m_pitch = -89.0f;
    }
    updateCameraVectors();
}

void Camera::updateCameraVectors() {
    // Obliczanie wektora "front" na podstawie kątów Eulera
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    // Wektor prawy i górny
    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}
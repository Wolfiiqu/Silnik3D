#pragma once

#include <glm/glm.hpp>

// Kamera FPS (swobodny lot). Orientacja oparta o katy Eulera (yaw/pitch).
class Camera {
public:
    explicit Camera(const glm::vec3& position = glm::vec3(0.0f, 2.0f, 6.0f),
                    float yaw = -90.0f,
                    float pitch = -10.0f);

    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix(float aspectRatio) const;

    void processKeyboard(bool forward, bool backward, bool left, bool right,
                         bool up, bool down, float deltaTime, float speedMultiplier = 1.0f);
    // dx/dy w pikselach, dy dodatnie = ruch myszy w dol.
    void processMouseMovement(float dx, float dy, bool constrainPitch = true);
    void processMouseScroll(float yoffset);

    void lookAt(const glm::vec3& target);
    void reset(const glm::vec3& position = glm::vec3(0.0f, 2.0f, 6.0f),
               float yaw = -90.0f,
               float pitch = -10.0f);

    void setPosition(const glm::vec3& position) { m_position = position; }
    const glm::vec3& getPosition() const { return m_position; }
    const glm::vec3& getFront() const { return m_front; }
    const glm::vec3& getUp() const { return m_up; }
    const glm::vec3& getRight() const { return m_right; }

    void setMovementSpeed(float speed);
    float getMovementSpeed() const { return m_movementSpeed; }
    void setMouseSensitivity(float sensitivity) { m_mouseSensitivity = sensitivity; }
    float getMouseSensitivity() const { return m_mouseSensitivity; }

    void setFOV(float degrees);
    float getFOV() const { return m_fov; }
    void setClipPlanes(float nearPlane, float farPlane);
    float getYaw() const { return m_yaw; }
    float getPitch() const { return m_pitch; }

private:
    void updateVectors();

    glm::vec3 m_position;
    glm::vec3 m_front;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::vec3 m_worldUp;

    float m_yaw;
    float m_pitch;
    float m_movementSpeed = 6.0f;
    float m_mouseSensitivity = 0.12f;
    float m_fov = 55.0f;
    float m_nearPlane = 0.1f;
    float m_farPlane = 500.0f;
};

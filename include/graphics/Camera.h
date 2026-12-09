#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 3.0f));
    
    // Macierze
    glm::mat4 getViewMatrix() const;
    glm::mat4 getProjectionMatrix(float aspectRatio) const;
    void getPosition(float x, float y, float z);
    // Ruch
    void moveForward(float deltaTime);
    void moveBackward(float deltaTime);
    void moveLeft(float deltaTime);
    void moveRight(float deltaTime);
    
    // Obrót myszą
    void processMouseMovement(float xoffset, float yoffset, bool constrainPitch = true);

    glm::vec3 getPosition() const { return m_position; }
    float getMovementSpeed() const { return m_movementSpeed; }

private:
    void updateCameraVectors();

    glm::vec3 m_position;
    glm::vec3 m_front;
    glm::vec3 m_up;
    glm::vec3 m_right;
    glm::vec3 m_worldUp;

    // Kąty Eulera
    float m_yaw;
    float m_pitch;

    // Ustawienia
    float m_movementSpeed;
    float m_mouseSensitivity;
    float m_zoom;
};
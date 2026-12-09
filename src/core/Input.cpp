#include "core/Input.h"
#include <GLFW/glfw3.h>

Input::Input() : m_window(nullptr), m_lastX(0.0), m_lastY(0.0), m_firstMouse(true) {}

void Input::update(GLFWwindow* window) {
    m_window = window;
    if (glfwGetKey(m_window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(m_window, true);
}

bool Input::isKeyPressed(int key) const {
    if (!m_window) return false;
    return glfwGetKey(m_window, key) == GLFW_PRESS;
}

void Input::getMousePosition(double& x, double& y) const {
    if (!m_window) return;
    glfwGetCursorPos(m_window, &x, &y);
}

void Input::setCursorDisabled(bool disabled) {
    if (!m_window) return;
    glfwSetInputMode(m_window, GLFW_CURSOR, disabled ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    m_firstMouse = true; // Reset przy zmianie trybu
}
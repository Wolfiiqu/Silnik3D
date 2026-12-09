#include "core/Input.h"

#include <GLFW/glfw3.h>

Input::Input() = default;

void Input::attach(GLFWwindow* window) {
    m_window = window;
    if (!m_window) {
        return;
    }

    glfwSetWindowUserPointer(m_window, this);
    glfwSetKeyCallback(m_window, keyCallback);
    glfwSetMouseButtonCallback(m_window, mouseButtonCallback);
    glfwSetCursorPosCallback(m_window, cursorPositionCallback);
    glfwSetScrollCallback(m_window, scrollCallback);
}

void Input::update() {
    for (int key = 0; key < kKeyCount; ++key) {
        m_pressedKeys[key] = (m_keys[key] && !m_previousKeys[key]) ? 1 : 0;
        m_releasedKeys[key] = (!m_keys[key] && m_previousKeys[key]) ? 1 : 0;
        m_previousKeys[key] = m_keys[key];
    }

    for (int button = 0; button < kMouseButtonCount; ++button) {
        m_pressedMouseButtons[button] =
            (m_mouseButtons[button] && !m_previousMouseButtons[button]) ? 1 : 0;
        m_releasedMouseButtons[button] =
            (!m_mouseButtons[button] && m_previousMouseButtons[button]) ? 1 : 0;
        m_previousMouseButtons[button] = m_mouseButtons[button];
    }

    m_mouseDelta = m_pendingMouseDelta;
    m_pendingMouseDelta = glm::vec2(0.0f);

    m_scrollDelta = m_pendingScroll;
    m_pendingScroll = 0.0f;
}

bool Input::isKeyDown(int key) const {
    if (key < 0 || key >= kKeyCount) {
        return false;
    }
    return m_keys[key] != 0;
}

bool Input::wasKeyPressed(int key) const {
    if (key < 0 || key >= kKeyCount) {
        return false;
    }
    return m_pressedKeys[key] != 0;
}

bool Input::wasKeyReleased(int key) const {
    if (key < 0 || key >= kKeyCount) {
        return false;
    }
    return m_releasedKeys[key] != 0;
}

bool Input::isMouseButtonDown(int button) const {
    if (button < 0 || button >= kMouseButtonCount) {
        return false;
    }
    return m_mouseButtons[button] != 0;
}

bool Input::wasMouseButtonPressed(int button) const {
    if (button < 0 || button >= kMouseButtonCount) {
        return false;
    }
    return m_pressedMouseButtons[button] != 0;
}

bool Input::wasMouseButtonReleased(int button) const {
    if (button < 0 || button >= kMouseButtonCount) {
        return false;
    }
    return m_releasedMouseButtons[button] != 0;
}

void Input::setCursorCaptured(bool captured) {
    if (!m_window) {
        return;
    }
    m_cursorCaptured = captured;
    glfwSetInputMode(m_window, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    if (captured && glfwRawMouseMotionSupported()) {
        glfwSetInputMode(m_window, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
    } else {
        glfwSetInputMode(m_window, GLFW_RAW_MOUSE_MOTION, GLFW_FALSE);
    }
    m_firstMouse = true;
}

void Input::keyCallback(GLFWwindow* window, int key, int, int action, int) {
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (!input || key < 0 || key >= kKeyCount) {
        return;
    }
    if (action == GLFW_PRESS) {
        input->m_keys[key] = 1;
    } else if (action == GLFW_RELEASE) {
        input->m_keys[key] = 0;
    }
}

void Input::mouseButtonCallback(GLFWwindow* window, int button, int action, int) {
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (!input || button < 0 || button >= kMouseButtonCount) {
        return;
    }
    input->m_mouseButtons[button] = (action == GLFW_PRESS) ? 1 : 0;
}

void Input::cursorPositionCallback(GLFWwindow* window, double x, double y) {
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (!input) {
        return;
    }

    input->m_mousePosition = glm::vec2(static_cast<float>(x), static_cast<float>(y));

    if (input->m_firstMouse) {
        input->m_lastMouseX = x;
        input->m_lastMouseY = y;
        input->m_firstMouse = false;
        return;
    }

    const double dx = x - input->m_lastMouseX;
    const double dy = y - input->m_lastMouseY;
    input->m_lastMouseX = x;
    input->m_lastMouseY = y;

    input->m_pendingMouseDelta.x += static_cast<float>(dx);
    input->m_pendingMouseDelta.y += static_cast<float>(dy);
}

void Input::scrollCallback(GLFWwindow* window, double, double yoffset) {
    auto* input = static_cast<Input*>(glfwGetWindowUserPointer(window));
    if (input) {
        input->m_pendingScroll += static_cast<float>(yoffset);
    }
}

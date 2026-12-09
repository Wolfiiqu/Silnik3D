#pragma once

#include <array>
#include <glm/glm.hpp>

struct GLFWwindow;

// Stan klawiatury i myszy.
// Callbacki GLFW zapisuja surowy stan, a update() wyznacza zbocza
// (wcisniete/puszczone w tej klatce) oraz delty myszy.
class Input {
public:
    Input();

    void attach(GLFWwindow* window);
    void update();

    bool isKeyDown(int key) const;
    bool wasKeyPressed(int key) const;
    bool wasKeyReleased(int key) const;

    bool isMouseButtonDown(int button) const;
    bool wasMouseButtonPressed(int button) const;
    bool wasMouseButtonReleased(int button) const;

    glm::vec2 getMousePosition() const { return m_mousePosition; }
    glm::vec2 getMouseDelta() const { return m_mouseDelta; }
    float getScrollDelta() const { return m_scrollDelta; }

    // Tryb FPS: kursor schowany i blokowany w oknie.
    void setCursorCaptured(bool captured);
    bool isCursorCaptured() const { return m_cursorCaptured; }
    void toggleCursorCapture() { setCursorCaptured(!m_cursorCaptured); }

private:
    static constexpr int kKeyCount = 512;
    static constexpr int kMouseButtonCount = 16;

    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void cursorPositionCallback(GLFWwindow* window, double x, double y);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);

    GLFWwindow* m_window = nullptr;

    std::array<unsigned char, kKeyCount> m_keys{};
    std::array<unsigned char, kKeyCount> m_previousKeys{};
    std::array<unsigned char, kKeyCount> m_pressedKeys{};
    std::array<unsigned char, kKeyCount> m_releasedKeys{};

    std::array<unsigned char, kMouseButtonCount> m_mouseButtons{};
    std::array<unsigned char, kMouseButtonCount> m_previousMouseButtons{};
    std::array<unsigned char, kMouseButtonCount> m_pressedMouseButtons{};
    std::array<unsigned char, kMouseButtonCount> m_releasedMouseButtons{};

    glm::vec2 m_mousePosition{0.0f};
    glm::vec2 m_mouseDelta{0.0f};
    glm::vec2 m_pendingMouseDelta{0.0f};
    float m_scrollDelta = 0.0f;
    float m_pendingScroll = 0.0f;

    double m_lastMouseX = 0.0;
    double m_lastMouseY = 0.0;
    bool m_firstMouse = true;
    bool m_cursorCaptured = false;
};

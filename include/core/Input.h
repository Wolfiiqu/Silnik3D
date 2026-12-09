#pragma once

struct GLFWwindow;

class Input {
public:
    Input();
    void update(GLFWwindow* window);
    bool isKeyPressed(int key) const;

    // Nowe metody do obsługi myszy
    void getMousePosition(double& x, double& y) const;
    void setCursorDisabled(bool disabled);

private:
    GLFWwindow* m_window;
    double m_lastX, m_lastY;
    bool m_firstMouse;
};
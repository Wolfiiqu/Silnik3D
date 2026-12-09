#pragma once

#include <string>

struct GLFWwindow;

// Okno GLFW + kontekst OpenGL 3.3 Core.
class Window {
public:
    Window(int width, int height, const std::string& title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool isValid() const { return m_window != nullptr; }

    bool shouldClose() const;
    void requestClose();
    void pollEvents();
    void swapBuffers();

    void setTitle(const std::string& title);
    void setVSync(bool enabled);
    bool isVSyncEnabled() const { return m_vsync; }
    void toggleVSync() { setVSync(!m_vsync); }

    GLFWwindow* getNativeWindow() const { return m_window; }

    int getWidth() const;
    int getHeight() const;
    float getAspectRatio() const;

    void setCursorCaptured(bool captured);
    bool isCursorCaptured() const { return m_cursorCaptured; }

private:
    GLFWwindow* m_window = nullptr;
    bool m_vsync = true;
    bool m_cursorCaptured = false;
};

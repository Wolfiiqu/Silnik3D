#pragma once

struct GLFWwindow;

class Window {
public:
    Window(int width, int height, const char* title);
    ~Window();

    // Zwraca true, jeśli użytkownik kliknął "X" lub wcisnął ESC
    bool shouldClose() const;
    
    // Podmienia bufory (wyświetla nowo narysowaną klatkę)
    void swapBuffers() const;
    
    // Pobiera zdarzenia (klawiatura, mysz, itp.)
    void pollEvents() const;
    
    // Ustawia tytuł okna (przydatne do wyświetlania FPS)
    void setTitle(const char* title) const;

    // Zwraca surowy wskaźnik do okna GLFW (przydatne dla Input i Renderera)
    GLFWwindow* getNativeWindow() const { return m_window; }

    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

private:
    GLFWwindow* m_window;
    int m_width;
    int m_height;
};
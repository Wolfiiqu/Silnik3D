#include "core/Window.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

// Callback do zmiany rozmiaru okna (musi być poza klasą lub jako static)
static void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

Window::Window(int width, int height, const char* title)
    : m_width(width), m_height(height)
{
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!m_window) {
        std::cerr << "Blad tworzenia okna GLFW\n";
        return;
    }

    glfwMakeContextCurrent(m_window);
    glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);

    // Włączenie V-Sync (blokuje renderowanie do odświeżania monitora)
    glfwSwapInterval(1);

    // Inicjalizacja GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Blad inicjalizacji GLAD\n";
        return;
    }

    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST); // Włączamy bufor głębi dla 3D
}

Window::~Window() {
    if (m_window) {
        glfwDestroyWindow(m_window);
    }
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(m_window);
}

void Window::swapBuffers() const {
    glfwSwapBuffers(m_window);
}

void Window::pollEvents() const {
    glfwPollEvents();
}

void Window::setTitle(const char* title) const {
    glfwSetWindowTitle(m_window, title);
}
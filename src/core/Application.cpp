#include "core/Application.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <sstream>

Application::Application(int width, int height, const std::string& title)
    : m_baseTitle(title) {
    if (!glfwInit()) {
        std::cerr << "[Application] Nie udalo sie zainicjalizowac GLFW.\n";
        return;
    }

    m_window = std::make_unique<Window>(width, height, title);
    if (!m_window->isValid()) {
        std::cerr << "[Application] Okno jest nieprawidlowe - koncze.\n";
        return;
    }

    m_input.attach(m_window->getNativeWindow());

    m_renderer = std::make_unique<Renderer>();
    if (!m_renderer->initialize()) {
        std::cerr << "[Application] Renderer nie zostal zainicjalizowany.\n";
        return;
    }

    m_renderer->setViewport(m_window->getWidth(), m_window->getHeight());
    m_lastWidth = m_window->getWidth();
    m_lastHeight = m_window->getHeight();
}

Application::~Application() {
    // Kolejnosc ma znaczenie: najpierw zasoby OpenGL, potem okno, na koncu GLFW.
    m_renderer.reset();
    m_window.reset();
    glfwTerminate();
}

void Application::run() {
    if (!m_window || !m_window->isValid() || !m_renderer) {
        return;
    }

    onStart();

    while (!m_window->shouldClose()) {
        m_window->pollEvents();
        m_input.update();

        // Domyslnie ESC zamyka aplikacje. Demo moze przechwycic klawisz
        // w onUpdate, jesli chce inne zachowanie.
        if (m_input.wasKeyPressed(GLFW_KEY_ESCAPE)) {
            m_window->requestClose();
        }

        m_time.update();

        const int width = m_window->getWidth();
        const int height = m_window->getHeight();
        if (width != m_lastWidth || height != m_lastHeight) {
            m_lastWidth = width;
            m_lastHeight = height;
            onResize(width, height);
        }

        m_renderer->setViewport(width, height);
        onUpdate(static_cast<float>(m_time.getDeltaTime()));
        onRender();

        m_window->swapBuffers();

        m_titleTimer += m_time.getDeltaTime();
        if (m_titleTimer >= 0.25) {
            m_titleTimer = 0.0;
            updateWindowTitle();
        }
    }
}

void Application::updateWindowTitle() {
    if (!m_window) {
        return;
    }
    std::ostringstream stream;
    stream << m_baseTitle
           << " | FPS: " << static_cast<int>(m_time.getFPS())
           << " | VSync: " << (m_window->isVSyncEnabled() ? "ON" : "OFF")
           << " | " << m_window->getWidth() << 'x' << m_window->getHeight();
    m_window->setTitle(stream.str());
}

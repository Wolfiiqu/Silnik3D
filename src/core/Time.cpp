#include "core/Time.h"
#include <GLFW/glfw3.h>

Time::Time() 
    : m_lastTime(glfwGetTime()), m_deltaTime(0.0), 
      m_fpsTimer(0.0), m_frameCount(0), m_fps(0.0) {}

void Time::update() {
    double currentTime = glfwGetTime();
    m_deltaTime = currentTime - m_lastTime;
    m_lastTime = currentTime;

    // Zliczanie FPS (aktualizacja co 0.5 sekundy)
    m_frameCount++;
    m_fpsTimer += m_deltaTime;
    if (m_fpsTimer >= 0.5) {
        m_fps = m_frameCount / m_fpsTimer;
        m_frameCount = 0;
        m_fpsTimer = 0.0;
    }
}
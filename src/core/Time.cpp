#include "core/Time.h"

#include <GLFW/glfw3.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>
#endif

#include <algorithm>
#include <chrono>
#include <thread>

Time::Time()
    : m_lastTime(0.0),
      m_hasLastTime(false),
      m_deltaTime(0.0),
      m_totalTime(0.0),
      m_fpsTimer(0.0),
      m_fps(0.0),
      m_frameCount(0),
      m_fpsLimit(0) {
#ifdef _WIN32
    // Domyslna rozdzielczosc timera Windows to ~15.6 ms, co uniemozliwia
    // precyzyjny limit 60/120/144/240 FPS. Podnosimy ja do 1 ms.
    timeBeginPeriod(1);
#endif
}

Time::~Time() {
#ifdef _WIN32
    timeEndPeriod(1);
#endif
}

void Time::update() {
    // Limiter klatek: najpierw zwykly sleep, ostatni 1 ms to dokladne dosypianie
    // (Windows ma z natury dosc niska rozdzielczosc sleep).
    if (m_hasLastTime && m_fpsLimit > 0) {
        const double target = m_lastTime + 1.0 / static_cast<double>(m_fpsLimit);
        while (glfwGetTime() < target - 0.001) {
#ifdef _WIN32
            // Uwaga: na MinGW std::this_thread::sleep_for(1ms) potrafi spac
            // ~15.6 ms (zgrubna rozdzielczosc timera), przez co limit 30 FPS
            // dawal w praktyce ~21 FPS. Sleep(1) po timeBeginPeriod(1) jest
            // dokladny (~1.7 ms).
            Sleep(1);
#else
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
#endif
        }
        while (glfwGetTime() < target) {
            // celowe krecenie sie przez ulamek milisekundy
        }
    }

    const double now = glfwGetTime();
    if (!m_hasLastTime) {
        // Pierwsza klatka: nie znamy jeszcze znacznika czasu, wiec zerujemy
        // delte (unikamy skoku po dlugim ladowaniu assetow i wywolania
        // glfwGetTime() przed glfwInit()).
        m_lastTime = now;
        m_hasLastTime = true;
        return;
    }

    const double rawDelta = now - m_lastTime;
    m_deltaTime = std::clamp(rawDelta, 0.0, 0.25); // ochrona przed skokami po pauzie
    m_totalTime += m_deltaTime;
    m_lastTime = now;

    ++m_frameCount;
    m_fpsTimer += rawDelta;
    if (m_fpsTimer >= 0.5) {
        m_fps = static_cast<double>(m_frameCount) / m_fpsTimer;
        m_fpsTimer = 0.0;
        m_frameCount = 0;
    }
}

void Time::setFPSLimit(int limit) {
    m_fpsLimit = std::max(0, limit);
}

void Time::cycleFPSLimit() {
    switch (m_fpsLimit) {
        case 0: m_fpsLimit = 30; break;
        case 30: m_fpsLimit = 60; break;
        case 60: m_fpsLimit = 120; break;
        case 120: m_fpsLimit = 144; break;
        case 144: m_fpsLimit = 240; break;
        default: m_fpsLimit = 0; break;
    }
}

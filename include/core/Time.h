#pragma once

class Time {
public:
    Time();
    
    // Wywoływane raz na klatkę - aktualizuje deltę i FPS
    void update();
    
    // Zwraca czas od ostatniej klatki w sekundach (np. 0.016 dla 60 FPS)
    double getDeltaTime() const { return m_deltaTime; }
    
    // Zwraca aktualną liczbę klatek na sekundę
    double getFPS() const { return m_fps; }

private:
    double m_lastTime;
    double m_deltaTime;
    double m_fpsTimer;
    int m_frameCount;
    double m_fps;
};
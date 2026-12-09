#pragma once

// Zegar silnika: delta time, czas calkowity, FPS oraz opcjonalny limit klatek.
class Time {
public:
    Time();
    ~Time();

    // Wywolywane raz na klatke. Aktualizuje delte/FPS oraz (opcjonalnie)
    // czeka, az minie czas potrzebny do utrzymania limitu klatek.
    void update();

    double getDeltaTime() const { return m_deltaTime; }
    double getTotalTime() const { return m_totalTime; }
    double getFPS() const { return m_fps; }
    unsigned long long getFrameCount() const { return m_frameCount; }

    // 0 = brak limitu. Wartosc jest ustawiana niezaleznie od V-Sync.
    void setFPSLimit(int limit);
    int getFPSLimit() const { return m_fpsLimit; }
    void cycleFPSLimit();

private:
    double m_lastTime;
    bool m_hasLastTime;
    double m_deltaTime;
    double m_totalTime;
    double m_fpsTimer;
    double m_fps;
    unsigned long long m_frameCount;
    int m_fpsLimit;
};

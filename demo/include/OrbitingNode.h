#pragma once

#include "scene/Node.h"

// Wezel demonstracyjny: obraca sie wokol wlasnej osi Y z zadana predkoscia.
// Dzieci tego wezla (np. planeta na offsecie) dzieki hierarchii zaczynaja
// krazyc wokol rodzica.
class OrbitingNode : public Node {
public:
    OrbitingNode(std::string name, float degreesPerSecond);

    void setDegreesPerSecond(float value) { m_degreesPerSecond = value; }
    float getDegreesPerSecond() const { return m_degreesPerSecond; }

protected:
    void updateSelf(float deltaTime) override;

private:
    float m_degreesPerSecond = 30.0f;
};

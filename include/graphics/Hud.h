#pragma once

#include "graphics/Shader.h"

#include <glm/glm.hpp>

#include <string>
#include <vector>

// Lekki renderer tekstu 2D (stb_easy_font) do HUD-a demo.
// Rysuje tekst i prostokaty bezposrednio w przestrzeni ekranu.
class Hud {
public:
    Hud();
    ~Hud();

    Hud(const Hud&) = delete;
    Hud& operator=(const Hud&) = delete;

    bool initialize();
    void shutdown();

    void beginFrame(int screenWidth, int screenHeight);
    void drawText(const std::string& text, float x, float y, float scale,
                  const glm::vec4& color = glm::vec4(1.0f));
    void drawRect(float x, float y, float width, float height, const glm::vec4& color);
    void endFrame();

    static float measureTextWidth(const std::string& text, float scale);
    static float getLineHeight(float scale);

private:
    void drawVertices(const std::vector<unsigned char>& vertices);
    void drawQuad(const glm::vec2& min, const glm::vec2& max, const glm::vec4& color);

    Shader m_shader;
    unsigned int m_vao = 0;
    unsigned int m_vbo = 0;
    int m_width = 1;
    int m_height = 1;
    std::vector<unsigned char> m_scratch;
};

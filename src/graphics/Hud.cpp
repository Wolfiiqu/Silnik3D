#include "graphics/Hud.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cstring>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "stb_easy_font.h"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

namespace {
constexpr int kVertexStride = 16; // 3 floaty pozycji + 4 bajty koloru

const char* kHudVertexShader = R"GLSL(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;

uniform mat4 uProjection;
uniform vec2 uOffset;
uniform float uScale;

out vec4 vColor;

void main() {
    vec3 position = vec3(aPos.xy * uScale + uOffset, 0.0);
    gl_Position = uProjection * vec4(position, 1.0);
    vColor = aColor;
}
)GLSL";

const char* kHudFragmentShader = R"GLSL(
#version 330 core
in vec4 vColor;
out vec4 FragColor;
void main() {
    FragColor = vColor;
}
)GLSL";

unsigned char toByte(float value) {
    return static_cast<unsigned char>(std::clamp(value, 0.0f, 1.0f) * 255.0f + 0.5f);
}

void writeVertex(unsigned char* destination, float x, float y, const glm::vec4& color) {
    std::memcpy(destination + 0, &x, sizeof(float));
    std::memcpy(destination + 4, &y, sizeof(float));
    const float z = 0.0f;
    std::memcpy(destination + 8, &z, sizeof(float));
    destination[12] = toByte(color.r);
    destination[13] = toByte(color.g);
    destination[14] = toByte(color.b);
    destination[15] = toByte(color.a);
}
} // namespace

Hud::Hud() = default;

Hud::~Hud() {
    shutdown();
}

bool Hud::initialize() {
    if (!m_shader.loadFromSource(kHudVertexShader, kHudFragmentShader)) {
        return false;
    }

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, kVertexStride, reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, kVertexStride,
                          reinterpret_cast<void*>(12));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    return true;
}

void Hud::shutdown() {
    if (m_vbo != 0) {
        glDeleteBuffers(1, &m_vbo);
        m_vbo = 0;
    }
    if (m_vao != 0) {
        glDeleteVertexArrays(1, &m_vao);
        m_vao = 0;
    }
}

void Hud::beginFrame(int screenWidth, int screenHeight) {
    m_width = std::max(1, screenWidth);
    m_height = std::max(1, screenHeight);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    m_shader.use();
    const glm::mat4 projection = glm::ortho(0.0f, static_cast<float>(m_width),
                                            static_cast<float>(m_height), 0.0f,
                                            -1.0f, 1.0f);
    m_shader.setMat4("uProjection", projection);
}

void Hud::drawText(const std::string& text, float x, float y, float scale,
                   const glm::vec4& color) {
    if (text.empty()) {
        return;
    }

    std::vector<char> characters(text.begin(), text.end());
    characters.push_back('\0');

    unsigned char textColor[4] = {
        toByte(color.r), toByte(color.g), toByte(color.b), toByte(color.a)
    };

    const int bufferSize = static_cast<int>(text.size() * 512 + 2048);
    m_scratch.assign(static_cast<std::size_t>(bufferSize), 0);

    const int quads = stb_easy_font_print(0.0f, 0.0f, characters.data(), textColor,
                                          m_scratch.data(), bufferSize);
    if (quads <= 0) {
        return;
    }

    std::vector<unsigned char> vertices(static_cast<std::size_t>(quads) * 6 * kVertexStride, 0);
    const unsigned char* source = m_scratch.data();
    for (int quad = 0; quad < quads; ++quad) {
        const unsigned char* quadData = source + static_cast<std::size_t>(quad) * 4 * kVertexStride;
        unsigned char* out = vertices.data() + static_cast<std::size_t>(quad) * 6 * kVertexStride;

        std::memcpy(out + 0 * kVertexStride, quadData + 0 * kVertexStride, kVertexStride);
        std::memcpy(out + 1 * kVertexStride, quadData + 1 * kVertexStride, kVertexStride);
        std::memcpy(out + 2 * kVertexStride, quadData + 2 * kVertexStride, kVertexStride);
        std::memcpy(out + 3 * kVertexStride, quadData + 0 * kVertexStride, kVertexStride);
        std::memcpy(out + 4 * kVertexStride, quadData + 2 * kVertexStride, kVertexStride);
        std::memcpy(out + 5 * kVertexStride, quadData + 3 * kVertexStride, kVertexStride);
    }

    m_shader.use();
    m_shader.setVec2("uOffset", glm::vec2(x, y));
    m_shader.setFloat("uScale", scale);
    drawVertices(vertices);
}

void Hud::drawRect(float x, float y, float width, float height, const glm::vec4& color) {
    std::vector<unsigned char> vertices(6 * kVertexStride, 0);
    writeVertex(vertices.data() + 0 * kVertexStride, x, y, color);
    writeVertex(vertices.data() + 1 * kVertexStride, x + width, y, color);
    writeVertex(vertices.data() + 2 * kVertexStride, x + width, y + height, color);
    writeVertex(vertices.data() + 3 * kVertexStride, x, y, color);
    writeVertex(vertices.data() + 4 * kVertexStride, x + width, y + height, color);
    writeVertex(vertices.data() + 5 * kVertexStride, x, y + height, color);

    m_shader.use();
    m_shader.setVec2("uOffset", glm::vec2(0.0f));
    m_shader.setFloat("uScale", 1.0f);
    drawVertices(vertices);
}

void Hud::endFrame() {
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
}

void Hud::drawVertices(const std::vector<unsigned char>& vertices) {
    if (vertices.empty() || m_vao == 0) {
        return;
    }

    glBindVertexArray(m_vao);
    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(vertices.size()),
                 vertices.data(),
                 GL_STREAM_DRAW);
    glDrawArrays(GL_TRIANGLES, 0,
                 static_cast<GLsizei>(vertices.size() / kVertexStride));
    glBindVertexArray(0);
}

float Hud::measureTextWidth(const std::string& text, float scale) {
    std::vector<char> characters(text.begin(), text.end());
    characters.push_back('\0');
    return static_cast<float>(stb_easy_font_width(characters.data())) * scale;
}

float Hud::getLineHeight(float scale) {
    return 14.0f * scale;
}

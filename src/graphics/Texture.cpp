#include "graphics/Texture.h"

#include <glad/glad.h>

#include <algorithm>
#include <iostream>
#include <vector>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

Texture::Texture() = default;

Texture::~Texture() {
    cleanup();
}

bool Texture::loadFromFile(const std::string& path, bool flipVertically) {
    stbi_set_flip_vertically_on_load(flipVertically ? 1 : 0);

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 4);
    if (!pixels) {
        std::cerr << "[Texture] Nie mozna zaladowac: " << path
                  << " (" << stbi_failure_reason() << ")\n";
        return false;
    }

    upload(pixels, width, height);
    stbi_image_free(pixels);
    return true;
}

bool Texture::createFromPixels(int width, int height, const unsigned char* rgbaPixels) {
    if (width <= 0 || height <= 0 || !rgbaPixels) {
        return false;
    }
    upload(rgbaPixels, width, height);
    return true;
}

bool Texture::createCheckerboard(int size, int tiles, const glm::vec3& colorA, const glm::vec3& colorB) {
    if (size <= 0 || tiles <= 0) {
        return false;
    }

    std::vector<unsigned char> pixels(static_cast<std::size_t>(size) * size * 4);
    const int tileSize = std::max(1, size / tiles);

    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            const bool even = ((x / tileSize) + (y / tileSize)) % 2 == 0;
            const glm::vec3& color = even ? colorA : colorB;
            const std::size_t index = (static_cast<std::size_t>(y) * size + x) * 4;
            pixels[index + 0] = static_cast<unsigned char>(std::clamp(color.r, 0.0f, 1.0f) * 255.0f);
            pixels[index + 1] = static_cast<unsigned char>(std::clamp(color.g, 0.0f, 1.0f) * 255.0f);
            pixels[index + 2] = static_cast<unsigned char>(std::clamp(color.b, 0.0f, 1.0f) * 255.0f);
            pixels[index + 3] = 255;
        }
    }

    upload(pixels.data(), size, size);
    return true;
}

bool Texture::createSolid(int size, const glm::vec3& color) {
    return createCheckerboard(size, 1, color, color);
}

void Texture::bind(int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, m_id);
}

void Texture::unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::setWrap(bool repeat) {
    m_repeat = repeat;
    if (m_id == 0) {
        return;
    }
    glBindTexture(GL_TEXTURE_2D, m_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
}

void Texture::setFilter(bool smooth) {
    m_smooth = smooth;
    if (m_id == 0) {
        return;
    }
    glBindTexture(GL_TEXTURE_2D, m_id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, smooth ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, smooth ? GL_LINEAR : GL_NEAREST);
}

void Texture::cleanup() {
    if (m_id != 0) {
        glDeleteTextures(1, &m_id);
        m_id = 0;
    }
    m_width = 0;
    m_height = 0;
}

void Texture::upload(const unsigned char* rgbaPixels, int width, int height) {
    if (m_id == 0) {
        glGenTextures(1, &m_id);
    }

    glBindTexture(GL_TEXTURE_2D, m_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgbaPixels);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, m_repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, m_repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, m_smooth ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, m_smooth ? GL_LINEAR : GL_NEAREST);

    glBindTexture(GL_TEXTURE_2D, 0);

    m_width = width;
    m_height = height;
}

std::shared_ptr<Texture> Texture::makeCheckerboard(int size, int tiles,
                                                   const glm::vec3& colorA,
                                                   const glm::vec3& colorB) {
    auto texture = std::make_shared<Texture>();
    texture->createCheckerboard(size, tiles, colorA, colorB);
    return texture;
}

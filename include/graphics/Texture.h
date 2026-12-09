#pragma once

#include <glm/glm.hpp>

#include <memory>
#include <string>

// Tekstura 2D OpenGL. Obsluguje ladowanie plikow (stb_image) oraz
// generowanie tekstur proceduralnych.
class Texture {
public:
    Texture();
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    bool loadFromFile(const std::string& path, bool flipVertically = true);
    bool createFromPixels(int width, int height, const unsigned char* rgbaPixels);
    bool createCheckerboard(int size, int tiles,
                            const glm::vec3& colorA = glm::vec3(0.85f),
                            const glm::vec3& colorB = glm::vec3(0.15f));
    bool createSolid(int size, const glm::vec3& color);

    void bind(int unit = 0) const;
    void unbind() const;
    void setWrap(bool repeat);
    void setFilter(bool smooth);
    void cleanup();

    unsigned int getID() const { return m_id; }
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    bool isValid() const { return m_id != 0; }

    static std::shared_ptr<Texture> makeCheckerboard(int size, int tiles,
                                                     const glm::vec3& colorA = glm::vec3(0.85f),
                                                     const glm::vec3& colorB = glm::vec3(0.15f));

private:
    void upload(const unsigned char* rgbaPixels, int width, int height);

    unsigned int m_id = 0;
    int m_width = 0;
    int m_height = 0;
    bool m_repeat = true;
    bool m_smooth = true;
};

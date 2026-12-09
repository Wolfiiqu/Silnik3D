#include "scene/Primitives.h"

#include <glm/gtc/constants.hpp>

#include <algorithm>
#include <array>
#include <cmath>

namespace {
constexpr float kPi = 3.14159265358979323846f;

void addVertex(std::vector<Vertex>& vertices,
               const glm::vec3& position,
               const glm::vec3& normal,
               const glm::vec2& texCoord) {
    vertices.push_back({position, normal, texCoord});
}

void addTriangle(std::vector<std::uint32_t>& indices,
                 std::uint32_t a, std::uint32_t b, std::uint32_t c) {
    indices.push_back(a);
    indices.push_back(b);
    indices.push_back(c);
}
} // namespace

namespace Primitives {

void generateCube(std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices) {
    outVertices.clear();
    outIndices.clear();

    struct Face {
        glm::vec3 normal;
        std::array<glm::vec3, 4> corners;
    };

    const std::array<Face, 6> faces = {{
        // +Z
        {{0.0f, 0.0f, 1.0f},
         {{{-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}}}},
        // -Z
        {{0.0f, 0.0f, -1.0f},
         {{{0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}}}},
        // -X
        {{-1.0f, 0.0f, 0.0f},
         {{{-0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}, {-0.5f, 0.5f, -0.5f}}}},
        // +X
        {{1.0f, 0.0f, 0.0f},
         {{{0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, 0.5f, 0.5f}}}},
        // +Y
        {{0.0f, 1.0f, 0.0f},
         {{{-0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}}}},
        // -Y
        {{0.0f, -1.0f, 0.0f},
         {{{-0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, -0.5f}, {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, 0.5f}}}},
    }};

    const std::array<glm::vec2, 4> uvs = {{
        {0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}
    }};

    for (const Face& face : faces) {
        const std::uint32_t base = static_cast<std::uint32_t>(outVertices.size());
        for (int i = 0; i < 4; ++i) {
            addVertex(outVertices, face.corners[static_cast<std::size_t>(i)], face.normal,
                      uvs[static_cast<std::size_t>(i)]);
        }
        addTriangle(outIndices, base + 0, base + 1, base + 2);
        addTriangle(outIndices, base + 0, base + 2, base + 3);
    }
}

void generateSphere(float radius, int slices, int stacks,
                    std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices) {
    outVertices.clear();
    outIndices.clear();

    slices = std::max(slices, 3);
    stacks = std::max(stacks, 2);

    for (int i = 0; i <= stacks; ++i) {
        const float v = static_cast<float>(i) / static_cast<float>(stacks);
        const float phi = kPi * 0.5f - v * kPi;
        const float y = std::sin(phi);
        const float ringRadius = std::cos(phi);

        for (int j = 0; j <= slices; ++j) {
            const float u = static_cast<float>(j) / static_cast<float>(slices);
            const float theta = u * 2.0f * kPi;
            const glm::vec3 normal(ringRadius * std::cos(theta), y, ringRadius * std::sin(theta));
            addVertex(outVertices, normal * radius, glm::normalize(normal), glm::vec2(u, 1.0f - v));
        }
    }

    const int row = slices + 1;
    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < slices; ++j) {
            const std::uint32_t a = static_cast<std::uint32_t>(i * row + j);
            const std::uint32_t b = static_cast<std::uint32_t>((i + 1) * row + j);
            const std::uint32_t c = b + 1;
            const std::uint32_t d = a + 1;

            if (i != stacks - 1) {
                addTriangle(outIndices, a, c, b);
            }
            if (i != 0) {
                addTriangle(outIndices, a, d, c);
            }
        }
    }
}

void generatePlane(float size, int subdivisions,
                   std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices) {
    outVertices.clear();
    outIndices.clear();

    subdivisions = std::max(subdivisions, 1);
    const float half = size * 0.5f;
    const float step = size / static_cast<float>(subdivisions);

    for (int z = 0; z <= subdivisions; ++z) {
        for (int x = 0; x <= subdivisions; ++x) {
            const float px = -half + static_cast<float>(x) * step;
            const float pz = -half + static_cast<float>(z) * step;
            addVertex(outVertices,
                      glm::vec3(px, 0.0f, pz),
                      glm::vec3(0.0f, 1.0f, 0.0f),
                      glm::vec2(static_cast<float>(x) / subdivisions,
                                static_cast<float>(z) / subdivisions));
        }
    }

    const int row = subdivisions + 1;
    for (int z = 0; z < subdivisions; ++z) {
        for (int x = 0; x < subdivisions; ++x) {
            const std::uint32_t a = static_cast<std::uint32_t>(z * row + x);
            const std::uint32_t b = a + 1;
            const std::uint32_t c = static_cast<std::uint32_t>((z + 1) * row + x + 1);
            const std::uint32_t d = c - 1;

            addTriangle(outIndices, a, c, b);
            addTriangle(outIndices, a, d, c);
        }
    }
}

void generateCylinder(float radius, float height, int slices,
                      std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices) {
    outVertices.clear();
    outIndices.clear();

    slices = std::max(slices, 3);
    const float halfHeight = height * 0.5f;

    // Bok
    for (int j = 0; j <= slices; ++j) {
        const float u = static_cast<float>(j) / static_cast<float>(slices);
        const float theta = u * 2.0f * kPi;
        const float x = std::cos(theta);
        const float z = std::sin(theta);
        const glm::vec3 normal(x, 0.0f, z);
        addVertex(outVertices, glm::vec3(x * radius, -halfHeight, z * radius), normal, glm::vec2(u, 0.0f));
        addVertex(outVertices, glm::vec3(x * radius, halfHeight, z * radius), normal, glm::vec2(u, 1.0f));
    }

    for (int j = 0; j < slices; ++j) {
        const std::uint32_t bottom0 = static_cast<std::uint32_t>(j * 2);
        const std::uint32_t top0 = bottom0 + 1;
        const std::uint32_t bottom1 = bottom0 + 2;
        const std::uint32_t top1 = bottom0 + 3;
        addTriangle(outIndices, bottom0, top0, top1);
        addTriangle(outIndices, bottom0, top1, bottom1);
    }

    // Gorna podstawa
    const std::uint32_t topCenter = static_cast<std::uint32_t>(outVertices.size());
    addVertex(outVertices, glm::vec3(0.0f, halfHeight, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f),
              glm::vec2(0.5f, 0.5f));
    const std::uint32_t topRing = static_cast<std::uint32_t>(outVertices.size());
    for (int j = 0; j <= slices; ++j) {
        const float theta = static_cast<float>(j) / static_cast<float>(slices) * 2.0f * kPi;
        const float x = std::cos(theta);
        const float z = std::sin(theta);
        addVertex(outVertices, glm::vec3(x * radius, halfHeight, z * radius),
                  glm::vec3(0.0f, 1.0f, 0.0f),
                  glm::vec2(x * 0.5f + 0.5f, z * 0.5f + 0.5f));
    }
    for (int j = 0; j < slices; ++j) {
        addTriangle(outIndices, topCenter, topRing + static_cast<std::uint32_t>(j + 1),
                    topRing + static_cast<std::uint32_t>(j));
    }

    // Dolna podstawa
    const std::uint32_t bottomCenter = static_cast<std::uint32_t>(outVertices.size());
    addVertex(outVertices, glm::vec3(0.0f, -halfHeight, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f),
              glm::vec2(0.5f, 0.5f));
    const std::uint32_t bottomRing = static_cast<std::uint32_t>(outVertices.size());
    for (int j = 0; j <= slices; ++j) {
        const float theta = static_cast<float>(j) / static_cast<float>(slices) * 2.0f * kPi;
        const float x = std::cos(theta);
        const float z = std::sin(theta);
        addVertex(outVertices, glm::vec3(x * radius, -halfHeight, z * radius),
                  glm::vec3(0.0f, -1.0f, 0.0f),
                  glm::vec2(x * 0.5f + 0.5f, z * 0.5f + 0.5f));
    }
    for (int j = 0; j < slices; ++j) {
        addTriangle(outIndices, bottomCenter, bottomRing + static_cast<std::uint32_t>(j),
                    bottomRing + static_cast<std::uint32_t>(j + 1));
    }
}

void generateCone(float radius, float height, int slices,
                  std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices) {
    outVertices.clear();
    outIndices.clear();

    slices = std::max(slices, 3);
    const float halfHeight = height * 0.5f;
    const float slope = radius / std::max(height, 0.0001f);

    // Powierzchnia boczna
    for (int j = 0; j < slices; ++j) {
        const float u0 = static_cast<float>(j) / static_cast<float>(slices);
        const float u1 = static_cast<float>(j + 1) / static_cast<float>(slices);
        const float theta0 = u0 * 2.0f * kPi;
        const float theta1 = u1 * 2.0f * kPi;
        const float thetaMid = (theta0 + theta1) * 0.5f;

        const glm::vec3 apexNormal(std::cos(thetaMid), 0.0f, std::sin(thetaMid));
        const glm::vec3 base0(std::cos(theta0) * radius, -halfHeight, std::sin(theta0) * radius);
        const glm::vec3 base1(std::cos(theta1) * radius, -halfHeight, std::sin(theta1) * radius);
        const glm::vec3 baseNormal0 =
            glm::normalize(glm::vec3(std::cos(theta0), slope, std::sin(theta0)));
        const glm::vec3 baseNormal1 =
            glm::normalize(glm::vec3(std::cos(theta1), slope, std::sin(theta1)));

        const std::uint32_t apex = static_cast<std::uint32_t>(outVertices.size());
        addVertex(outVertices, glm::vec3(0.0f, halfHeight, 0.0f), apexNormal,
                  glm::vec2((u0 + u1) * 0.5f, 1.0f));
        addVertex(outVertices, base1, baseNormal1, glm::vec2(u1, 0.0f));
        addVertex(outVertices, base0, baseNormal0, glm::vec2(u0, 0.0f));
        addTriangle(outIndices, apex, apex + 1, apex + 2);
    }

    // Dolna podstawa
    const std::uint32_t center = static_cast<std::uint32_t>(outVertices.size());
    addVertex(outVertices, glm::vec3(0.0f, -halfHeight, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f),
              glm::vec2(0.5f, 0.5f));
    const std::uint32_t ring = static_cast<std::uint32_t>(outVertices.size());
    for (int j = 0; j <= slices; ++j) {
        const float theta = static_cast<float>(j) / static_cast<float>(slices) * 2.0f * kPi;
        const float x = std::cos(theta);
        const float z = std::sin(theta);
        addVertex(outVertices, glm::vec3(x * radius, -halfHeight, z * radius),
                  glm::vec3(0.0f, -1.0f, 0.0f),
                  glm::vec2(x * 0.5f + 0.5f, z * 0.5f + 0.5f));
    }
    for (int j = 0; j < slices; ++j) {
        addTriangle(outIndices, center, ring + static_cast<std::uint32_t>(j),
                    ring + static_cast<std::uint32_t>(j + 1));
    }
}

void generateTorus(float majorRadius, float minorRadius, int majorSegments, int minorSegments,
                   std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices) {
    outVertices.clear();
    outIndices.clear();

    majorSegments = std::max(majorSegments, 3);
    minorSegments = std::max(minorSegments, 3);

    for (int i = 0; i <= majorSegments; ++i) {
        const float u = static_cast<float>(i) / static_cast<float>(majorSegments);
        const float theta = u * 2.0f * kPi;
        const float ct = std::cos(theta);
        const float st = std::sin(theta);

        for (int j = 0; j <= minorSegments; ++j) {
            const float v = static_cast<float>(j) / static_cast<float>(minorSegments);
            const float phi = v * 2.0f * kPi;
            const float cp = std::cos(phi);
            const float sp = std::sin(phi);

            const glm::vec3 normal(cp * ct, sp, cp * st);
            const glm::vec3 position((majorRadius + minorRadius * cp) * ct,
                                     minorRadius * sp,
                                     (majorRadius + minorRadius * cp) * st);
            addVertex(outVertices, position, glm::normalize(normal), glm::vec2(u, v));
        }
    }

    const int row = minorSegments + 1;
    for (int i = 0; i < majorSegments; ++i) {
        for (int j = 0; j < minorSegments; ++j) {
            const std::uint32_t a = static_cast<std::uint32_t>(i * row + j);
            const std::uint32_t b = static_cast<std::uint32_t>((i + 1) * row + j);
            const std::uint32_t c = b + 1;
            const std::uint32_t d = a + 1;

            addTriangle(outIndices, a, c, b);
            addTriangle(outIndices, a, d, c);
        }
    }
}

} // namespace Primitives

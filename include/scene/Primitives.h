#pragma once

#include "graphics/Mesh.h"

#include <cstdint>
#include <vector>

// Generatory siatek prymitywow 3D. Kazdy prymityw ma pozycje, normalne i UV.
namespace Primitives {

void generateCube(std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices);

void generateSphere(float radius, int slices, int stacks,
                    std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices);

void generatePlane(float size, int subdivisions,
                   std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices);

void generateCylinder(float radius, float height, int slices,
                      std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices);

void generateCone(float radius, float height, int slices,
                  std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices);

void generateTorus(float majorRadius, float minorRadius, int majorSegments, int minorSegments,
                   std::vector<Vertex>& outVertices, std::vector<std::uint32_t>& outIndices);

} // namespace Primitives

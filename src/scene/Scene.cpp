#include "scene/Scene.h"

#include "graphics/Renderer.h"

#include <glm/gtc/matrix_transform.hpp>

#include <utility>

Scene::Scene(std::string name) : m_name(std::move(name)), m_root("SceneRoot") {}

void Scene::update(float deltaTime) {
    m_root.update(deltaTime);
}

void Scene::render(Renderer& renderer) const {
    m_root.render(renderer, glm::mat4(1.0f));
}

void Scene::clear() {
    m_root.clearChildren();
}

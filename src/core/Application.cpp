#include "core/Application.h"
#include "scene/Primitives.h" // Dodane
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/gtc/matrix_transform.hpp> // Dodane do macierzy

Application::Application()
    : m_baseTitle("Silnik 3D"), m_titleUpdateTimer(0.0)
{
    if (!glfwInit()) return;
    m_window = std::make_unique<Window>(800, 600, m_baseTitle.c_str());
    m_camera = std::make_unique<Camera>(glm::vec3(0.0f, 0.0f, 3.0f));
    // --- INICJALIZACJA SHADERA ---
    m_basicShader = std::make_unique<Shader>();

    // Prosty shader wierzchołków (Vertex Shader)
    const char* vShaderSrc = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec3 aNormal;

        uniform mat4 uModel;
        uniform mat4 uView;
        uniform mat4 uProjection;

        out vec3 Normal;
        out vec3 FragPos;

        void main() {
            // Pozycja wierzchołka w przestrzeni świata
            FragPos = vec3(uModel * vec4(aPos, 1.0));
            // Normalna przekształcona macierzą modelu (na razie zakładamy brak skalowania niejednorodnego)
            Normal = mat3(transpose(inverse(uModel))) * aNormal;

            gl_Position = uProjection * uView * vec4(FragPos, 1.0);
        }
    )";

    // Prosty shader pikseli (Fragment Shader) - kolor pomarańczowy
    const char* fShaderSrc = R"(
        #version 330 core
        out vec4 FragColor;
        void main() {
            FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);
        }
    )";

    if (!m_basicShader->loadFromSource(vShaderSrc, fShaderSrc)) {
        std::cerr << "Nie udalo sie zaladowac shaderow!\n";
    }

    // --- INICJALIZACJA SIATKI ---
    m_cubeMesh = std::make_unique<Mesh>();
    std::vector<float> vertices;
    std::vector<unsigned int> indices;
    Primitives::generateCube(vertices, indices);
    m_cubeMesh->setup(vertices, indices);
}

Application::~Application() {
    glfwTerminate();
}

void Application::run() {
    if (!m_window || !m_window->getNativeWindow()) return;
    while (!m_window->shouldClose()) {
        m_input.setCursorDisabled(true);
        m_time.update();
        m_input.update(m_window->getNativeWindow());
        update();
        render();
        m_window->pollEvents();
        m_window->swapBuffers();

        m_titleUpdateTimer += m_time.getDeltaTime();
        if (m_titleUpdateTimer >= 0.5) {
            std::string newTitle = m_baseTitle + " | FPS: " + std::to_string((int)m_time.getFPS());
            m_window->setTitle(newTitle.c_str());
            m_titleUpdateTimer = 0.0;
        }
    }
}

void Application::update() {
    float dt = m_time.getDeltaTime();

    // Ruch klawiaturą
    if (m_input.isKeyPressed(GLFW_KEY_W)) m_camera->moveForward(dt);
    if (m_input.isKeyPressed(GLFW_KEY_S)) m_camera->moveBackward(dt);
    if (m_input.isKeyPressed(GLFW_KEY_A)) m_camera->moveLeft(dt);
    if (m_input.isKeyPressed(GLFW_KEY_D)) m_camera->moveRight(dt);

    // Ruch myszą (tylko jeśli kursor jest wyłączony)
    double xpos, ypos;
    m_input.getMousePosition(xpos, ypos);

    static double lastX = 0, lastY = 0;
    static bool firstMouse = true;

    if (firstMouse) {
        lastX = xpos; lastY = ypos; firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // odwrócone, bo y rośnie w dół
    lastX = xpos; lastY = ypos;

    m_camera->processMouseMovement(xoffset, yoffset);
}

void Application::render() {
    glClearColor(0.1f, 0.2f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // --- RYSOWANIE SZEŚCIANU ---
    if (m_basicShader && m_cubeMesh) {
        m_basicShader->use();

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::rotate(model, glm::radians(45.0f), glm::vec3(0.5f, 1.0f, 0.0f));

        glm::mat4 view = m_camera->getViewMatrix();
        float aspect = (float)m_window->getWidth() / (float)m_window->getHeight();
        glm::mat4 projection = m_camera->getProjectionMatrix(aspect);

        m_basicShader->setMat4("uModel", model);
        m_basicShader->setMat4("uView", view);
        m_basicShader->setMat4("uProjection", projection);

        // --- NOWE: Ustawienia oświetlenia ---
        m_basicShader->setVec3("uLightPos", glm::vec3(2.0f, 3.0f, 2.0f));   // Pozycja światła
        m_basicShader->setVec3("uLightColor", glm::vec3(1.0f, 1.0f, 1.0f)); // Białe światło
        m_basicShader->setVec3("uObjectColor", glm::vec3(1.0f, 0.5f, 0.2f)); // Pomarańczowy obiekt
        m_basicShader->setVec3("uViewPos", m_camera->getPosition());          // Pozycja kamery

        m_cubeMesh->draw();
    }
}
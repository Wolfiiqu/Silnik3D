#pragma once
#include "core/Window.h"
#include "core/Time.h"
#include "core/Input.h"
#include "graphics/Shader.h"
#include "graphics/Mesh.h"
#include "graphics/Camera.h"
#include <memory>
#include <string>

class Application {
public:
    Application();
    ~Application();
    void run();

private:
    void update();
    void render();
    std::unique_ptr<Camera> m_camera;
    std::unique_ptr<Window> m_window;
    Time m_time;
    Input m_input;

    // Nowe obiekty
    std::unique_ptr<Shader> m_basicShader;
    std::unique_ptr<Mesh> m_cubeMesh;
    
    std::string m_baseTitle;
    double m_titleUpdateTimer;
};
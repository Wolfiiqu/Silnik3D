#pragma once

#include "core/Input.h"
#include "core/Time.h"
#include "core/Window.h"
#include "graphics/Renderer.h"

#include <memory>
#include <string>

// Bazowa klasa aplikacji. Spina okno, wejscie, zegar i renderer,
// a konkretna gra/demo dziedziczy po niej i nadpisuje onStart/onUpdate/onRender.
class Application {
public:
    Application(int width, int height, const std::string& title);
    virtual ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    void run();

    Window& getWindow() { return *m_window; }
    Input& getInput() { return m_input; }
    Time& getTime() { return m_time; }
    Renderer& getRenderer() { return *m_renderer; }

    void setBaseTitle(const std::string& title) { m_baseTitle = title; }

protected:
    virtual void onStart() {}
    virtual void onUpdate(float deltaTime) { (void)deltaTime; }
    virtual void onRender() {}
    virtual void onResize(int width, int height) { (void)width; (void)height; }

private:
    void updateWindowTitle();

    std::unique_ptr<Window> m_window;
    std::unique_ptr<Renderer> m_renderer;
    Input m_input;
    Time m_time;

    std::string m_baseTitle;
    double m_titleTimer = 0.0;
    int m_lastWidth = 0;
    int m_lastHeight = 0;
};

cmake_minimum_required(VERSION 3.16)
project(Silnik3D LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.3.8
        GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(glfw)

FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        0.9.9.8
        GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(glm)

# GLAD jest dolaczony do repozytorium (external/glad), dzieki czemu
# konfiguracja nie wymaga dodatkowych instalacji.
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# ---------------------------------------------------------------------------
# Biblioteka silnika (bez punktu wejscia - main znajduje sie w demo/src i game/src).
# ---------------------------------------------------------------------------
add_library(silnik3d STATIC
        src/core/Application.cpp
        src/core/Window.cpp
        src/core/Input.cpp
        src/core/Time.cpp

        src/graphics/Shader.cpp
        src/graphics/Mesh.cpp
        src/graphics/Texture.cpp
        src/graphics/Material.cpp
        src/graphics/Camera.cpp
        src/graphics/Light.cpp
        src/graphics/Renderer.cpp
        src/graphics/Hud.cpp

        src/scene/Node.cpp
        src/scene/Entity.cpp
        src/scene/LightNode.cpp
        src/scene/Scene.cpp
        src/scene/Primitives.cpp

        src/math/Transform.cpp
)

target_include_directories(silnik3d
        PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/include
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/external/stb
)

target_link_libraries(silnik3d PUBLIC glad glfw glm::glm)

if (WIN32)
    target_link_libraries(silnik3d PUBLIC opengl32 winmm)
endif ()

# ---------------------------------------------------------------------------
# Demo technologiczne (osobny katalog demo/include + demo/src).
# ---------------------------------------------------------------------------
add_executable(demo
        demo/src/main.cpp
        demo/src/DemoApp.cpp
        demo/src/OrbitingNode.cpp
)

target_include_directories(demo PRIVATE demo/include)
target_link_libraries(demo PRIVATE silnik3d)
target_compile_definitions(demo PRIVATE
        DEMO_ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/demo/assets"
)

# ---------------------------------------------------------------------------
# Gra "Slope 3D" (osobny katalog game/include + game/src).
# ---------------------------------------------------------------------------
add_executable(game
        game/src/main.cpp
        game/src/SlopeGame.cpp
)

target_include_directories(game PRIVATE game/include)
target_link_libraries(game PRIVATE silnik3d)

if (MSVC)
    target_compile_options(silnik3d PRIVATE /W4)
    target_compile_options(demo PRIVATE /W4)
    target_compile_options(game PRIVATE /W4)
else ()
    target_compile_options(silnik3d PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(demo PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic)
endif ()

# Dzieki statycznemu linkowaniu runtime programy uruchamiaja sie takze poza
# CLion, bez potrzeby kopiowania libstdc++-6.dll / libgcc_s_seh-1.dll.
if (MINGW)
    target_link_options(demo PRIVATE -static-libgcc -static-libstdc++)
    target_link_options(game PRIVATE -static-libgcc -static-libstdc++)
endif ()

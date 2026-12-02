
cmake_minimum_required(VERSION 3.20)

project(EngineMaxing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(box2d 3.1 CONFIG REQUIRED)

find_path(STB_INCLUDE_DIRS "stb_image.h")

if(NOT STB_INCLUDE_DIRS)
    message(FATAL_ERROR "stb_image.h not found")
endif()

add_executable(EngineMaxing
    Engine/src/main.cpp
    Engine/src/Window.cpp
    Engine/src/Shader.cpp
    Engine/src/Renderer2D.cpp
    Engine/src/Texture2D.cpp
    Engine/src/EngineTime.cpp
    Engine/src/InputManager.cpp
    Engine/src/ResourceManager.cpp
    Engine/src/Actor.cpp
    Engine/src/Level.cpp
    Engine/src/Animation.cpp
    Engine/src/ParallaxBackground.cpp
    Engine/src/PhysicsWorld.cpp
    Engine/src/PhysicsBody.cpp
    Engine/src/Collider.cpp
    Game/src/Player.cpp
    Game/src/TestObstacle.cpp
   "Game/src/TestObstacle.cpp" "Engine/include/Renderer.h")

target_include_directories(EngineMaxing PRIVATE
    Engine/include
    Game/include
    ${STB_INCLUDE_DIRS}
)

target_link_libraries(EngineMaxing PRIVATE
    SDL3::SDL3
    glad::glad
    OpenGL::GL
    glm::glm
    box2d::box2d
)

target_compile_definitions(EngineMaxing PRIVATE
    ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/Assets"
)

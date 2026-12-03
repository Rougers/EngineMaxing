cmake_minimum_required(VERSION 3.20)

project(EngineMaxing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ========================================
# Dependencies
# ========================================

find_package(SDL3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(box2d 3.1 CONFIG REQUIRED)

find_path(STB_INCLUDE_DIRS "stb_image.h")

if(NOT STB_INCLUDE_DIRS)
    message(FATAL_ERROR "stb_image.h not found")
endif()

# ========================================
# Engine - Static Library
# ========================================

add_library(EngineMaxing STATIC

    Engine/src/Application.cpp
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

)

target_include_directories(EngineMaxing

    PUBLIC
        Engine/include

    PRIVATE
        ${STB_INCLUDE_DIRS}

)

target_link_libraries(EngineMaxing

    PUBLIC
        SDL3::SDL3
        glm::glm
        box2d::box2d

    PRIVATE
        glad::glad
        OpenGL::GL

)

target_compile_definitions(EngineMaxing PRIVATE

    ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/Assets"

)

# ========================================
# Game - Executable
# ========================================

add_executable(Xenon2000

    Game/src/main.cpp
    Game/src/XenonGame.cpp
    Game/src/Player.cpp
    Game/src/TestObstacle.cpp
    Game/src/Missile.cpp
    Game/src/Loner.cpp
    Game/src/Explosion.cpp
    Game/src/EnemyProjectile.cpp
    Game/src/Enemy.cpp
    Game/src/Rusher.cpp
    Game/src/EnemySpawner.cpp

)

target_include_directories(Xenon2000 PRIVATE

    Game/include

)

target_link_libraries(Xenon2000 PRIVATE

    EngineMaxing

)

target_compile_definitions(Xenon2000 PRIVATE

    ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/Assets"

)

# AddressSanitizer

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

if(ENABLE_ASAN)

    if(MSVC)

        target_compile_options(
            EngineMaxing PRIVATE
            /fsanitize=address
            /Zi
        )

        target_compile_options(
            Xenon2000 PRIVATE
            /fsanitize=address
            /Zi
        )

        target_link_options(
            Xenon2000 PRIVATE
            /INCREMENTAL:NO
        )

    else()

        target_compile_options(
            EngineMaxing PRIVATE
            -fsanitize=address
            -fno-omit-frame-pointer
        )

        target_compile_options(
            Xenon2000 PRIVATE
            -fsanitize=address
            -fno-omit-frame-pointer
        )

        target_link_options(
            Xenon2000 PRIVATE
            -fsanitize=address
        )

    endif()

endif()
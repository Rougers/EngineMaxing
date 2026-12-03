
# EngineMaxing

EngineMaxing is a 2D game engine developed in C++ as part of the ATGP and Computer Graphics courses of the Digital Games and Multimedia degree at Politécnico de Leiria.

The engine is used to develop Xenon2000, a 2D vertical scrolling shooter.

## Requirements

- Windows 10 or Windows 11 (64-bit)
- Visual Studio with Desktop Development with C++
- Git
- CMake
- Ninja
- Internet connection for the initial setup
- OpenGL 3.3 compatible graphics card

## Installation

1. Clone the GitHub repository using Git or GitHub Desktop.
2. Open the cloned EngineMaxing folder.
3. Run `setup.bat`.
4. Wait until the setup is completed successfully.

The setup script initializes the Git submodules and prepares vcpkg.

## Build and Run

1. Open Visual Studio.
2. Select "Open a local folder".
3. Select the EngineMaxing folder.
4. Select the Windows Debug CMake preset.
5. Wait for CMake to configure the project and install the dependencies.
6. Build the project using Ctrl + Shift + B.
7. Select Xenon2000.exe as the startup target.
8. Press Ctrl + F5 to run the game.


## Command Line Build and Run

Open the x64 Native Tools Command Prompt for Visual Studio and navigate to the project root.

Initialize the project dependencies:

```cmd x64
git clone https://github.com/Rougers/EngineMaxing
```

```cmd x64
cd EngineMaxing
```

```cmd x64
setup.bat
```

Configure the project:

```cmd x64
cmake --preset windows-debug
```

Build the project:

```cmd x64
cmake --build build
```

Run the game:

```cmd x64
build\Xenon2000.exe
```

The project can be built and executed without opening the Visual Studio IDE.


## Manual Setup

Alternatively, the setup can be performed manually by running the following commands from the project root:

```cmd
git submodule update --init --recursive
vcpkg\bootstrap-vcpkg.bat -disableMetrics
```



## Game Controls

| Action | Keyboard | Gamepad |
| --- | --- | --- |
| Move | WASD / Arrow Keys | Left Stick / D-Pad |
| Shoot | Space | A (Xbox) / Cross (PlayStation) |

## Engine Features

- Application and game loop
- Window management
- Abstract renderer
- 2D sprite rendering
- Shader management
- Texture management
- Resource management
- Keyboard and gamepad input
- Actor and level management
- Sprite sheet animations
- Parallax scrolling
- Physics and collision detection

## Libraries

- SDL3 - Window and input management
- OpenGL - Graphics rendering
- GLAD - OpenGL function loading
- GLM - Mathematics and transformations
- stb_image - Image loading
- Box2D - Physics and collision detection

All external library dependencies are managed through vcpkg.

## Project Structure

text
EngineMaxing/
├── Assets/
├── Engine/
│   ├── include/
│   └── src/
├── Game/
│   ├── include/
│   └── src/
├── vcpkg/
├── .gitignore
├── .gitmodules
├── CMakeLists.txt
├── CMakePresets.json
├── vcpkg.json
├── setup.bat
└── README.md


## Academic Project

Martim Claudino - 2023112031

Diogo Augusto - 2023110629

Degree: Digital Games and Multimedia

Institution: University of Leiria

Academic Year: 2026/2027

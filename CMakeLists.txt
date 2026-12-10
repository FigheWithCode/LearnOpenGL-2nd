cmake_minimum_required(VERSION 3.16)
project(LearnOpenGL-2nd LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(OpenGL_GL_PREFERENCE GLVND)
find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

# Use vendored glm instead of system package
set(GLM_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLM_BUILD_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/glm)

add_executable(Color
        src/Class/Color/Color.cpp
        third_party/Cube/Cube.cpp
        third_party/glad/src/glad.c
)

target_include_directories(Color PRIVATE
        third_party/glad/include
        third_party/stb
        third_party/Camera
        third_party/Shader
        third_party/Texture
        third_party/Cube
)

target_link_libraries(Color PRIVATE
        glfw
        OpenGL::GL
        glm::glm
)

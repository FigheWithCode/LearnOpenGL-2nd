#pragma once

#include<glad/glad.h>
#include <GLFW/glfw3.h>
#include<vector>

#include "Texture.h"
#include "Shader.h"
#include"Camera.h"

class Cube {
public:
    Cube(Shader shader);
    Shader shader;
    void draw(const Camera &cam);
    unsigned int vao,vbo;

private:
    std::vector<float> vertices;
};

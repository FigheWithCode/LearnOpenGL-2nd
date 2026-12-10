#define STB_IMAGE_IMPLEMENTATION
#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<glm/glm.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtc/matrix_transform.hpp>

#include"Texture.h"
#include"Shader.h"
#include"Cube.h"
#include"Camera.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glfwMakeContextCurrent(window);
    glViewport(0, 0, width, height);
}

void ProcessInput(GLFWwindow* window) {
    if (GLFW_PRESS == glfwGetKey(window, GLFW_KEY_ESCAPE)) {
        glfwSetWindowShouldClose(window, true);
    }
}

Camera cam;

glm::vec3 lightPos(0.85f, 1.f, 0.0f);

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 800, "Color", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    Camera camera;
    const char* vertexShaderPath = "src/Class/Color/vertex.glsl";
    const char* fragmentShaderPath = "src/Class/Color/LightFragment.glsl";

    Shader CubeShader(vertexShaderPath,fragmentShaderPath);
    Cube cube(CubeShader);

    const char* lightvertexShaderPath = "src/Class/Color/Lightvertex.glsl";
    const char* lightfragmentShaderPath = "src/Class/Color/Light.glsl";
    Shader LightShader(lightvertexShaderPath,lightfragmentShaderPath);
    // vao about light
    unsigned int lightVAO;
    glGenVertexArrays(1, &lightVAO);
    glBindVertexArray(lightVAO);
    glBindBuffer(GL_ARRAY_BUFFER,cube.vbo);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    cube.shader.Use();
    glm::vec3 ObjectColor = glm::vec3(1.0f,0.5f,0.31f);
    glm::vec3 LightColor = glm::vec3(1.0f,1.f,1.f);
    cube.shader.SetVec3("objectColor",ObjectColor);
    cube.shader.SetVec3("lightColor",LightColor);

    glEnable(GL_DEPTH_TEST);

    while (!glfwWindowShouldClose(window)){
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ProcessInput(window);

        cube.draw(cam);

        LightShader.Use();
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model , lightPos);
        model = glm::scale(model ,glm::vec3(.2f));
        LightShader.SetUniMat4("model",model);
        glm::mat4 view = glm::mat4(1.0f);
        view = cam.GetViewMatrix();
        LightShader.SetUniMat4("view",view);
        glm::mat4 projection = glm::mat4(1.0f);
        projection = glm::perspective(glm::radians(cam.Zoom), 800.f/800.f, 0.1f, 100.0f);
        LightShader.SetUniMat4("projection",projection);
        glBindVertexArray(lightVAO);

        glDrawArrays(GL_TRIANGLES, 0, 36);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwTerminate();
    return 0;
}

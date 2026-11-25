#pragma once

#include <stdio.h>
#include "GL\glew.h"
#include "GLFW\glfw3.h"


class Window
{
public:
    Window();

    Window(GLint windowWidth,
           GLint windowHeight);

    ~Window();

    int Initialize();

    GLfloat GetBufferWidth() const { return bufferWidth; }

    GLfloat GetBufferHeight() const { return bufferHeight; } 

    bool getShouldClose() const { return glfwWindowShouldClose(mainWindow); };

    void SwapBuffers() const { glfwSwapBuffers(mainWindow); }

private:
    GLFWwindow* mainWindow;
    GLint bufferWidth;
    GLint bufferHeight;
    GLint windowWidth;
    GLint windowHeight;
};

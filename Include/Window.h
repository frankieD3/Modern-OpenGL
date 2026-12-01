#pragma once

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

    bool   *getKeys() { return keys; }

    GLfloat getXChange();
    GLfloat getYChange();

    void SwapBuffers() const { glfwSwapBuffers(mainWindow); }

    void    SetWindowUserPointer() { return glfwSetWindowUserPointer( mainWindow, this ); }

  private:
    GLFWwindow* mainWindow;
    GLint bufferWidth;
    GLint bufferHeight;
    GLint windowWidth;
    GLint windowHeight;

    bool        keys[ 1024 ];

    GLfloat     lastX;
    GLfloat     lastY;
    GLfloat     xChange;
    GLfloat     yChange;
    bool        mouseFirstMoved;

    void        createCallbacks();
    static void handleKeys( GLFWwindow *window,
                            int         key,
                            int         scancode,
                            int         action,
                            int         mode );

    static void handleMouse( GLFWwindow *window,
                             double      xPos,
                             double      yPos );
};

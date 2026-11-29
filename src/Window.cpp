#include "Window.h"

Window::Window()
{
    windowWidth = 800;
    windowHeight = 600;
    bufferWidth = 0;
    bufferHeight = 0;
    mainWindow = nullptr;
}

Window::Window(GLint windowWidth, GLint windowHeight)
{
    this->windowWidth = windowWidth;
    this->windowHeight = windowHeight;
    bufferWidth = 0;
    bufferHeight = 0;
    mainWindow = nullptr;
}

Window::~Window()
{
    if (mainWindow)
    {
        glfwDestroyWindow(mainWindow);
        glfwTerminate();
        mainWindow = nullptr;
    }
}

int Window::Initialize()    
{

    // | 1 | Initialize GLFW
    // TODO: Handle the case where GLFW initialization fails
    //
    if (!glfwInit())
    {
        printf("GLFW initialization failed!");
        glfwTerminate();
        return -1;
    }

    // | 2 | Setup GLFW window properties
    // Set the required OpenGL version and profile
    //
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    // Core profile = No backwards compatibility
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // Allow forward compatibility
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // For MacOS compatibility

    // | 3 | Create a GLFW window
    // TODO: Handle the case where window creation fails
    //
    mainWindow = glfwCreateWindow(windowWidth, windowHeight, "OpenGL Window", nullptr, nullptr);
    if (!mainWindow)
    {
        printf("GLFW window creation failed!");
        glfwTerminate();
        return -1;
    }

    // | 4 | Make the OpenGL context current
    //
    glfwMakeContextCurrent(mainWindow);

    // | 5 | Initialize GLEW
    //
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        printf("GLEW initialization failed!");
        glfwDestroyWindow(mainWindow);
        glfwTerminate();
        return -1;
    }

    // | 6 | Enable depth testing, set the viewport, and get framebuffer size
    //
    glEnable(GL_DEPTH_TEST);
    glViewport(0, 0, windowWidth, windowHeight);
    glfwGetFramebufferSize(mainWindow, &bufferWidth, &bufferHeight);

    return 0;
}
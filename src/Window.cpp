#include "Window.h"

#include <stdio.h>

Window::Window()
    : windowWidth( 800 ),
      windowHeight( 600 ),
      bufferWidth( 0 ),
      bufferHeight( 0 ),
      mainWindow( nullptr ),
      lastX( 0.0f ),
      lastY( 0.0f ),
      xChange( 0.0f ),
      yChange( 0.0f ),
      mouseFirstMoved( true )
{
  for ( size_t i = 0; i < 1024; i++ )
    keys[ i ] = false;
}

Window::Window( GLint windowWidth,
                GLint windowHeight )
    : windowWidth( windowWidth ),
      windowHeight( windowHeight ),
      bufferWidth( 0 ),
      bufferHeight( 0 ),
      mainWindow( nullptr ),
      lastX( 0.0f ),
      lastY( 0.0f ),
      xChange( 0.0f ),
      yChange( 0.0f ),
      mouseFirstMoved( true )
{
  for ( size_t i = 0; i < 1024; i++ )
    keys[ i ] = false;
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

    // Set the window user pointer so callbacks can access this Window instance
    glfwSetWindowUserPointer( mainWindow, this );

    // Handle Key + Mouse Input
    createCallbacks();
    // Disable the cursor for capturing mouse movement
    glfwSetInputMode( mainWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED );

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

void Window::handleKeys( GLFWwindow *window,
                         int         key,
                         int         scancode,
                         int         action,
                         int         mode )
{
  Window *theWindow = static_cast<Window *>( glfwGetWindowUserPointer( window ) );
  if ( key == GLFW_KEY_ESCAPE && action == GLFW_PRESS )
  {
    glfwSetWindowShouldClose( window, GL_TRUE );
  }

  if ( key >= 0 && key < 1024 )
  {
    if ( action == GLFW_PRESS )
    {
      theWindow->keys[ key ] = true;
    } else if ( action == GLFW_RELEASE )
    {
      theWindow->keys[ key ] = false;
    }
  }
}

/// @brief Handles mouse movement events for the window
/// @param window The GLFW window that received the event
/// @param xPos The new x-coordinate of the mouse cursor
/// @param yPos The new y-coordinate of the mouse cursor
void Window::handleMouse( GLFWwindow *window,
                          double      xPos,
                          double      yPos )
{
  Window *theWindow = static_cast<Window *>( glfwGetWindowUserPointer( window ) );
  if ( theWindow->mouseFirstMoved )
  {
    theWindow->lastX           = xPos;
    theWindow->lastY           = yPos;
    theWindow->mouseFirstMoved = false;
  }

  theWindow->xChange = xPos - theWindow->lastX;
  theWindow->yChange = theWindow->lastY - yPos;
  theWindow->lastX   = xPos;
  theWindow->lastY   = yPos;
}

GLfloat Window::getXChange()
{
  GLfloat theChange = xChange;
  xChange           = 0.0f;
  return theChange;
}

GLfloat Window::getYChange()
{
  GLfloat theChange = yChange;
  yChange           = 0.0f;
  return theChange;
}

void Window::createCallbacks()
{
  glfwSetKeyCallback( mainWindow, handleKeys );
  glfwSetCursorPosCallback( mainWindow, handleMouse );
}
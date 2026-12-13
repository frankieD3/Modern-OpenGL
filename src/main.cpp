// #include <stdio.h>
// #include <string.h>

#include <vector>

// includes are from the build/_deps or build/_include directories
//
#include "GL/glew.h"
#include "GLFW/glfw3.h"
#include "spdlog/spdlog.h"
// #include "glm/glm.hpp"
// #include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

// Project-specific includes
//
#include "Camera.h"
#include "Window.h"
#include "mesh.h"
#include "shader.h"

// Window dimensions
const GLint WINDOW_WIDTH  = 1600;
const GLint WINDOW_HEIGHT = 1200;

/// @brief Global lists for meshes and shaders.
/// @note These lists store all the mesh and shader objects used in the application.
std::vector<Mesh>   meshList;
std::vector<Shader> shaderList;
Window              mainWindow;
Camera              camera;

// Timing variables for frame rate control
GLfloat            deltaTime = 0.0f; // Time between current frame and last frame
GLfloat            lastTime  = 0.0f; // Time of last frame

static const char *vShader   = "Shaders/shader.vert";

static const char *fShader   = "Shaders/shader.frag";

void               CreateObjects()
{
  // Vertex data and buffer setup for a triangle
  GLfloat vertices[] = {
      // Positions
      -1.0f, -1.0f, 0.0f, // Bottom-left vertex
      0.0f,  -1.0f, 1.0f, // Bottom-center vertex
      1.0f,  -1.0f, 0.0f, // Bottom-right vertex
      0.0f,  1.0f,  0.0f  // Top vertex
  };

  unsigned int indices[] = {
      0, 3, 1, // Bottom triangle
      1, 3, 2, // Top triangle
      2, 3, 0, // Right triangle
      0, 1, 2  // Bottom-left triangle
  };

  meshList.clear();
  meshList.reserve( 2 );

  meshList.emplace_back();
  meshList.back().CreateMesh( vertices, indices, 12, 12 );

  meshList.emplace_back();
  meshList.back().CreateMesh( vertices, indices, 12, 12 );
}

void CreateShaders()
{
  Shader *shaderObj = new Shader();
  shaderObj->CreateFromFiles( vShader, fShader );
  shaderList.push_back( *shaderObj );
}

int main()
{
  // | 1 | Initialize the main window
  //
  mainWindow = Window( WINDOW_WIDTH, WINDOW_HEIGHT );
  if ( mainWindow.Initialize() != 0 )
  {
    spdlog::error( "Failed to initialize the main window" );
    return -1;
  }

  // | 2 | Create the triangle
  //
  CreateObjects();

  // | 3 | Compile the shaders
  //
  CreateShaders();

  camera = Camera( glm::vec3( 0.0f, 0.0f, 0.0f ), glm::vec3( 0.0f, 1.0f, 0.0f ), -90.0f, 0.0f, 5.0f,
                   0.25f );
  GLuint    uniformProjection = 0;
  GLuint    uniformModel      = 0;
  GLuint    uniformView       = 0;
  glm::mat4 projection        = glm::perspective(
      glm::radians( 45.0f ), // Field of view angle in radians
      mainWindow.GetBufferWidth() / GLfloat( mainWindow.GetBufferHeight() ), // Aspect ratio
      0.1f,                                                                  // Near clipping plane
      100.0f );                                                              // Far clipping plane

  // | 4 | Set up the projection matrix and get uniform locations
  //

  // Main loop
  while ( !mainWindow.getShouldClose() )
  {

    GLfloat currentTime = glfwGetTime();
    deltaTime           = currentTime - lastTime;
    lastTime            = currentTime;

    // | 1 | Poll for and process events
    //
    glfwPollEvents();

    camera.keyControl( mainWindow.getKeys(), deltaTime );
    camera.mouseControl( mainWindow.getXChange(), mainWindow.getYChange() );

    // | 2 | Clear the window
    //
    glClearColor( 0.0f, 0.0f, 0.0f, 1.0f );
    glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

    // | 3 | Use the shader program for rendering
    //
    shaderList[ 0 ].UseShader();
    uniformModel      = shaderList[ 0 ].GetModelLocation();
    uniformProjection = shaderList[ 0 ].GetProjectionLocation();
    uniformView       = shaderList[ 0 ].GetViewLocation();

    // | 4 | Set up the model matrix for mesh 1 and render it
    //
    glm::mat4 model( 1.0f );

    model = glm::translate( model, glm::vec3( 0.0f, 0.0f, -2.5f ) );

    model = glm::scale( model, glm::vec3( 0.4f, 0.4f, 1.0f ) );

    glUniformMatrix4fv( uniformModel, 1, GL_FALSE, glm::value_ptr( model ) );

    glUniformMatrix4fv( uniformProjection, 1, GL_FALSE, glm::value_ptr( projection ) );

    glUniformMatrix4fv( uniformView, 1, GL_FALSE, glm::value_ptr( camera.calculateViewMatrix() ) );

    meshList[ 0 ].RenderMesh();

    // | 6 | Set up the model matrix for mesh 2 and render it
    //
    glm::mat4 model1 = glm::mat4( 1.0f );
    model1           = glm::translate( model1, glm::vec3( 0.0f, 1.0f, -2.5f ) );
    model1           = glm::scale( model1, glm::vec3( 0.4f, 0.4f, 1.0f ) );
    glUniformMatrix4fv( uniformModel, 1, GL_FALSE, glm::value_ptr( model1 ) );

    meshList[ 1 ].RenderMesh();

    glUseProgram( 0 );

    // | 7 | Swap buffers
    //
    mainWindow.SwapBuffers();
  }

  // Clean up and exit
  // The Window class destructor will handle cleanup
  mainWindow.~Window();
  return 0;
}
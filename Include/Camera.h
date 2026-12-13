#pragma once

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
  Camera( glm::vec3 startPosition,
          glm::vec3 startUp,
          GLfloat   startYaw,
          GLfloat   startPitch,
          GLfloat   startMovementSpeed,
          GLfloat   startTurnSpeed
         );
  
  Camera();

  ~Camera();

  void      keyControl( bool* keys, GLfloat deltaTime );
  void      mouseControl( GLfloat xChange, GLfloat yChange );
  glm::mat4  calculateViewMatrix();

private:
  glm::vec3 position;
  glm::vec3 front;
  glm::vec3 up;
  glm::vec3 worldUp;
  glm::vec3 right;

  GLfloat   yaw;
  GLfloat   pitch;
  GLfloat   movementSpeed;

  GLfloat   turnSpeed;

  void      update();
};
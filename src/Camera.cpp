#include "Camera.h"
#include <GLFW/glfw3.h>

Camera::Camera( glm::vec3 startPosition,
                glm::vec3 startUp,
                GLfloat   startYaw,
                GLfloat   startPitch,
                GLfloat   startMovementSpeed,
                GLfloat   startTurnSpeed )
    : position( startPosition ),
      front( 0.0f,
             0.0f,
             -1.0f ),
      up( startUp ),
      worldUp( startUp ),
      right( glm::normalize( glm::cross( front,
                                         worldUp ) ) ),
      yaw( startYaw ),
      pitch( startPitch ),
      movementSpeed( startMovementSpeed ),
      turnSpeed( startTurnSpeed )
{
    update();
}

Camera::Camera()
    : Camera( glm::vec3( 0.0f, 0.0f, 0.0f ),
              glm::vec3( 0.0f, 1.0f, 0.0f ),
              0.0f,
              0.0f,
              5.0f,
              0.5f )
{
}


Camera::~Camera() {}

void Camera::keyControl( bool* keys,
                         GLfloat deltaTime )
{
    GLfloat velocity = movementSpeed * deltaTime;

    if ( keys[ GLFW_KEY_W ] || keys[ GLFW_KEY_UP ] )
        position += front * velocity;
    if ( keys[ GLFW_KEY_S ] || keys[ GLFW_KEY_DOWN ] )
         position -= front * velocity;
    if ( keys[ GLFW_KEY_A ] || keys[ GLFW_KEY_LEFT ] )
        position += right * velocity;
    if ( keys[ GLFW_KEY_D ] || keys[ GLFW_KEY_RIGHT ] )
        position -= right * velocity;

    update();
}

void Camera::mouseControl( GLfloat xChange,
                           GLfloat yChange )
{
    xChange *= turnSpeed;
    yChange *= turnSpeed;

    yaw   += xChange;
    pitch += yChange;

    if ( pitch > 89.0f )
        pitch = 89.0f;
    if ( pitch < -89.0f )
        pitch = -89.0f;

    update();
}

glm::mat4 Camera::calculateViewMatrix()
{
    return glm::lookAt( position,
                        position + front,
                        up );
}


void Camera::update()
{
  front.x = cos( glm::radians( yaw ) ) * cos( glm::radians( pitch ) );
  front.y = sin( glm::radians( pitch ) );
  front.z = sin( glm::radians( yaw ) ) * cos( glm::radians( pitch ) );
  front   = glm::normalize( front );

  right = glm::normalize( glm::cross( front, worldUp ) );

  up    = glm::normalize( glm::cross( right, front ) );
}
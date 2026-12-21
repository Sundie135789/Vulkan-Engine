#include "headers/camera.hpp"
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
Camera::Camera(glm::vec3 position, glm::vec3 forward, VkExtent2D swapchainExtent)
: nearPlane(0.1f), farPlane(100.0f), aspect((float) swapchainExtent.width / (float) swapchainExtent.height), fov(45.0f), 
  position(position), forward(glm::normalize(forward))
{}

float Camera::GetNearPlane(){
  return this->nearPlane;
}
float Camera::GetFarPlane(){
  return this->farPlane;
}
float Camera::GetAspect(){
  return this->aspect;
}
float Camera::GetFOV(){
  return this->fov;
}

void Camera::SetAspect(float aspect){
  this->aspect = aspect;
}

glm::vec3 Camera::GetPosition(){
  return this->position;
}
glm::vec3 Camera::GetForward(){
  return this->forward;
}

glm::mat4 Camera::GetViewMatrix(){
  return glm::lookAt(position, position + forward, glm::vec3(0.0f, 1.0f, 0.0f));
}
glm::mat4 Camera::GetProjectionMatrix(){
  return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
}

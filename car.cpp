#include "headers/car.hpp"
#include <iostream>
constexpr float forwardSpeed = 15.0f;
constexpr float rotationSpeed = 15.0f;
Car::Car() : position({0.0f, 0.0f, 0.0f}), velocity({0.0f, 0.0f, 0.0f}), yaw(0.0f)
{}

void Car::Update(GLFWwindow* window, float deltaTime){

  if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    this->velocity.z -= forwardSpeed * deltaTime; 
  if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    this->velocity.z += forwardSpeed * deltaTime; 
  if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    this->yaw += rotationSpeed * deltaTime;
  if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    this->yaw -= rotationSpeed * deltaTime;
  this->position += velocity * deltaTime;
  this->velocity-= this->velocity* 1.5f * deltaTime;
}

glm::vec3 Car::GetPosition(){
  return this->position;
}
glm::vec3 Car::GetVelocity(){
 return this->velocity;
}
float Car::GetYaw(){
  return this->yaw;
}


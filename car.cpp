#include "headers/car.hpp"
#include <iostream>
constexpr float acceleration = 30.0f;
constexpr float rotationSpeed = 35.0f;
float friction= 2.5f;
Car::Car() : position({0.0f, 0.0f, 0.0f}), velocity({0.0f, 0.0f, 0.0f}), forward({0.0f, 0.0f, -1.0f}), yaw(0.0f)
{}

void Car::Update(GLFWwindow* window, float deltaTime){
  if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
    friction = 40.0f;
  else if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE)
    friction = 2.5f;
  if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    this->steering = Steering::LEFT;
  else if(glfwGetKey(window,GLFW_KEY_D) == GLFW_PRESS)
    this->steering = Steering::RIGHT;
  else 
    this->steering = Steering::FORWARD;
   if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
    if(steering != Steering::FORWARD){
      this->yaw += (steering == Steering::RIGHT) ? deltaTime * -rotationSpeed : rotationSpeed * deltaTime;
      float yawRad = glm::radians(this->yaw);
      this->forward.x = -sin(yawRad);
      this->forward.y = 0;
      this->forward.z = -cos(yawRad);
      this->forward = glm::normalize(this->forward);
    }
    this->velocity += this->forward * acceleration * deltaTime; 
   }
  if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS){
    if(steering != Steering::FORWARD){ 
      this->yaw += (steering == Steering::RIGHT) ? deltaTime * rotationSpeed : -rotationSpeed * deltaTime;
      float yawRad = glm::radians(this->yaw);
      this->forward.x = -sin(yawRad);
      this->forward.y = 0;
      this->forward.z = -cos(yawRad);
      this->forward = glm::normalize(this->forward);
    }
    this->velocity -= this->forward* acceleration * deltaTime;  
  }
  // final position changer
  this->position += velocity * deltaTime;
  // apply linear friction
  this->velocity-= this->velocity* friction * deltaTime;
}
void Car::Render(){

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


#include "headers/car.hpp"
#include <iostream>
constexpr float acceleration = 15.0f;
constexpr float rotationSpeed = 20.0f;
Car::Car() : position({0.0f, 0.0f, 0.0f}), velocity({0.0f, 0.0f, 0.0f}), forward({0.0f, 0.0f, -1.0f}), yaw(0.0f)
{}

void Car::Update(GLFWwindow* window, float deltaTime){
  /*
  if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    this->velocity += this->forward * acceleration * deltaTime; 
  if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    this->velocity -= this->forward* acceleration * deltaTime; 
*/
  // steering = left
  // yaw = 0
  //
  if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    this->steering = Steering::LEFT;
  else if(glfwGetKey(window,GLFW_KEY_D) == GLFW_PRESS)
    this->steering = Steering::RIGHT;
  else 
    this->steering = Steering::FORWARD;
  //translate
   if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS){
    if(steering != Steering::FORWARD){ // manipulate yaw, update forward vector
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
    if(steering != Steering::FORWARD){ // manipulate yaw, update forward vector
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


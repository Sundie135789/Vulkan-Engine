#pragma once
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
#include "steering.hpp"
class Car{
  public:
    Car();

    glm::vec3 GetPosition();
    glm::vec3 GetVelocity();
    float GetYaw();

    void Update(GLFWwindow* window, float deltaTime); // experimental
    void Render(); // experimental
  private:
    glm::vec3 position;
    glm::vec3 velocity;
    glm::vec3 forward;
    Steering steering = Steering::FORWARD;
    float yaw ;
};

#pragma once
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>
class Car{
  public:
    Car();

    glm::vec3 GetPosition();
    glm::vec3 GetVelocity();
    float GetYaw();

    void Update(GLFWwindow* window, float deltaTime); // experimental

  private:
    glm::vec3 position;
    glm::vec3 velocity;
    float yaw ;
};

#pragma once
#include <glm/glm.hpp>
#include <vulkan/vulkan.h>
class Camera{
  public:
    Camera(glm::vec3 position, glm::vec3 forward, VkExtent2D swapchainExtent);
    float GetNearPlane();
    float GetFarPlane();
    float GetAspect();
    float GetFOV();

    void SetAspect(float aspect);
    glm::vec3 GetPosition();
    glm::vec3 GetForward();
    glm::mat4 GetViewMatrix();
    glm::mat4 GetProjectionMatrix();
  private:
    float nearPlane;
    float farPlane;
    float aspect;
    float fov;
    glm::vec3 position;
    glm::vec3 forward;
};

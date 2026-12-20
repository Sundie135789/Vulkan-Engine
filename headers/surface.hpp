#pragma once
#include <vulkan/vulkan.hpp>
#include "window.hpp"

class Surface{
  public:
    Surface(VkInstance instance, GLFWwindow* window);
    VkSurfaceKHR GetHandle();
    void Destroy(VkInstance instance);
  private:
    VkSurfaceKHR surface = VK_NULL_HANDLE;
};

#include "headers/surface.hpp"
#include <iostream>
Surface::Surface(VkInstance instance, GLFWwindow *window){
  if(glfwCreateWindowSurface(instance, window, nullptr, &this->surface) == VK_SUCCESS)
    std::cout << "Created Surface\n";
  else
    std::cout << "Could not create Surface\n";
}
VkSurfaceKHR Surface::GetHandle(){
  return this->surface;
}
void Surface::Destroy(VkInstance instance){
  if(surface != VK_NULL_HANDLE){
    vkDestroySurfaceKHR(instance, surface, nullptr);
    surface = VK_NULL_HANDLE;
    std::cout << "Destroyed Surface\n";
  }
}

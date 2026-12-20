#include "headers/window.hpp"
#include <GLFW/glfw3.h>
#include <iostream>
Window::Window(int width, int height, const std::string& title){
  if(glfwInit())
    std::cout << "Initialized GLFW\n";
  else
    std::cout << "Could not initialize GLFW\n";
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
  window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
  if(!window)
    std::cout << "Could not create GLFW window\n";
  else
    std::cout << "Created GLFW window\n";
}
bool Window::ShouldClose() {
  return glfwWindowShouldClose(window);
}
VkExtent2D Window::GetFramebufferExtent(){
  int width, height;
  glfwGetFramebufferSize(this->window, &width, &height);
  return {
    static_cast<uint32_t>(width),
    static_cast<uint32_t>(height)
  };
}
double Window::GetTime(){
  return glfwGetTime();
}
double Window::CalculateDeltaTime(double& lastTime){
  double now = Window::GetTime();
  double deltaTime = now - lastTime;
  lastTime = now;
  return deltaTime;
}
void Window::ShowWindow(){
  glfwShowWindow(this->window);
}
void Window::PollEvents(){
  glfwPollEvents();
}
GLFWwindow* Window::GetHandle(){
  return this->window;
}
void Window::Destroy(){
  if(window != NULL){
    glfwDestroyWindow(window);
    window = NULL;
    glfwTerminate();
    std::cout << "Destroyed Window\n";
  }
}

#pragma once
#include <string>
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>
class Window{
  public:
    std::string title;
    int width, height;
    Window(int width, int hegiht, const std::string& title);
    bool ShouldClose();
    VkExtent2D GetFramebufferExtent();
    GLFWwindow* GetHandle();
    double CalculateDeltaTime(double& lastTime);
    double GetTime();
    void ShowWindow();
    void Init();
    void PollEvents();
    void Destroy();// important
  private:
    GLFWwindow* window;
};

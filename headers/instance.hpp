#pragma once
#include <string>
#include <vulkan/vulkan.h>

class Instance{
  public:
    std::string appName;
    bool enableValidation;
    Instance(const std::string& appName, bool enableValidation);
    VkInstance GetHandle();
    void Destroy();
  private:
    VkInstance instance = VK_NULL_HANDLE;
};

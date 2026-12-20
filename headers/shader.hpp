#pragma once
#include <string>
#include <vulkan/vulkan.h>
class Shader{
  public:
    Shader(VkDevice device, const std::string& path);
    VkShaderModule GetHandle();
    void Destroy(VkDevice device);
  private:
    VkShaderModule shaderModule=VK_NULL_HANDLE;
    std::string path;
};

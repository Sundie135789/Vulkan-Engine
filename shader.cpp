#include "headers/shader.hpp"
#include <fstream>
#include <vector>
#include <iostream>
Shader::Shader(VkDevice device, const std::string& path){
  this->path = path;
  std::ifstream file(path, std::ios::ate | std::ios::binary);
  if(!file.is_open())
    std::cout << "Could not open file: " << path << "\n";
  size_t codeSize = static_cast<size_t>(file.tellg());
  std::vector<char> buffer(codeSize);
  file.seekg(0);
  file.read(buffer.data(), codeSize);
  file.close();
  VkShaderModuleCreateInfo createInfo{
    .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .codeSize = codeSize,
      .pCode  = reinterpret_cast<const uint32_t*>(buffer.data())
  };
  if(vkCreateShaderModule(device, &createInfo, nullptr, &this->shaderModule) == VK_SUCCESS)
    std::cout << "Loaded Shader: " << path <<"\n";
  else
    std::cout << "Could not load Shader: " << path << "\n";
};
VkShaderModule Shader::GetHandle(){
  return this->shaderModule;
}
void Shader::Destroy(VkDevice device){
  if(shaderModule != VK_NULL_HANDLE){
    vkDestroyShaderModule(device, this->shaderModule, nullptr);
    shaderModule = VK_NULL_HANDLE;
  }
}

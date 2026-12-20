#include "headers/commandpool.hpp"
#include <iostream>
CommandPool::CommandPool(VkDevice device, uint32_t queueFamilyIndex){
  VkCommandPoolCreateInfo poolCreateInfo{
    .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
    .pNext = nullptr,
    .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
    .queueFamilyIndex =queueFamilyIndex 
  };
  if(vkCreateCommandPool(device, &poolCreateInfo, nullptr, &this->commandPool) == VK_SUCCESS)
    std::cout << "Created Command Pool\n";
  else
    std::cout << "Could not create Command Pool\n";
}
VkCommandPool CommandPool::GetHandle(){
  return this->commandPool;
}
void CommandPool::Destroy(VkDevice device){
  if(commandPool != VK_NULL_HANDLE){
    vkDestroyCommandPool(device, commandPool, nullptr);
    commandPool = VK_NULL_HANDLE;
    std::cout << "Destroyed Command Pool\n";
  }
}

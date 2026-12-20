#include "headers/semaphore.hpp"
#include <iostream>
Semaphore::Semaphore(VkDevice device){
  VkSemaphoreCreateInfo createInfo{
    .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0
  };
  if(vkCreateSemaphore(device, &createInfo, nullptr, &this->semaphore) == VK_SUCCESS)
    std::cout << "Created Semaphore\n";
  else
    std::cout << "Could not create Semaphore\n";
}
std::vector<Semaphore> Semaphore::CreateSemaphores(VkDevice device, uint32_t count){
  std::vector<Semaphore> semaphores;
  semaphores.reserve(count);
  for(uint32_t i=0;i<count;i++){
    semaphores.emplace_back(device);
  }
  return semaphores;
}
void Semaphore::Destroy(VkDevice device){
  if(semaphore != VK_NULL_HANDLE){
    vkDestroySemaphore(device, semaphore, nullptr);
    semaphore = VK_NULL_HANDLE;
    std::cout << "Destroyed Semaphore\n";
  }
}
void Semaphore::DestroySemaphores(VkDevice device, std::vector<Semaphore> renderFinishedSemaphores){
  for(auto& semaphore : renderFinishedSemaphores){
    semaphore.Destroy(device);
  }
}
VkSemaphore Semaphore::GetHandle(){
  return this->semaphore;
}

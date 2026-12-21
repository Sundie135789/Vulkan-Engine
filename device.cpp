#include "headers/device.hpp"
#include <iostream>
Device::Device(VkInstance instance){
  uint32_t count = 1;
  vkEnumeratePhysicalDevices(instance, &count, &this->physicalDevice);

  float priority = 1.0f;
  VkDeviceQueueCreateInfo queueCreateInfo{
    .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .queueFamilyIndex = this->queueFamilyIndex,
    .queueCount = 1,
    .pQueuePriorities = &priority
  };
  const char* deviceExtensions[]={
    VK_KHR_SWAPCHAIN_EXTENSION_NAME
  };
  VkPhysicalDeviceVulkan13Features features13 = {
    .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
    .pNext = NULL,
    .dynamicRendering = VK_TRUE
  };
  VkPhysicalDeviceFeatures deviceFeatures;
  deviceFeatures.samplerAnisotropy = VK_TRUE;

  VkDeviceCreateInfo deviceCreateInfo{
    .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
    .pNext = &features13,
    .queueCreateInfoCount = 1,
    .pQueueCreateInfos = &queueCreateInfo,
    .enabledExtensionCount = 1,
    .ppEnabledExtensionNames = deviceExtensions,
    .pEnabledFeatures = &deviceFeatures
  };
  if(vkCreateDevice(this->physicalDevice, &deviceCreateInfo, nullptr, &this->device)  == VK_SUCCESS)
    std::cout << "Created Device\n";
  else
    std::cout << "Could not create Device\n";
  vkGetDeviceQueue(this->device, this->queueFamilyIndex, 0, &this->graphicsQueue);
  VmaAllocatorCreateInfo allocatorInfo = {
    .physicalDevice = physicalDevice,
    .device = device,
    .instance = instance,
    .vulkanApiVersion = VK_API_VERSION_1_3,
  };
  vmaCreateAllocator(&allocatorInfo, &allocator);
  std::cout << "Created VMA Allocator\n";
}
void Device::Destroy(){
  /*if(allocator != VK_NULL_HANDLE){
    char *statsString = nullptr;
    vmaBuildStatsString(allocator, &statsString, VK_TRUE);
    printf("%s\n", statsString);
    vmaFreeStatsString(allocator ,statsString);*/

    vmaDestroyAllocator(allocator);
    std::cout << "Destroyed VMA Allocator\n";
  if(device != VK_NULL_HANDLE){
    vkDestroyDevice(device, nullptr);
    device = VK_NULL_HANDLE;
    std::cout << "Destroyed Device\n";
  }
}
void Device::WaitIdle(){
  vkDeviceWaitIdle(this->device);
}
VkQueue Device::GetGraphicsQueue(){
  return this->graphicsQueue;
}
VkDevice Device::GetHandle(){
  return this->device;
}
VmaAllocator Device::GetAllocator(){
  return this->allocator;
}
uint32_t Device::GetQueueFamilyIndex(){
  return this->queueFamilyIndex;
}
VkPhysicalDevice Device::GetPhysicalDevice(){
  return this->physicalDevice;
};

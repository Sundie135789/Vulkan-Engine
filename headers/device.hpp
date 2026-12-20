#pragma once

#include "instance.hpp"
#include "../vk_mem_alloc.h"
class Device{
  public:
    Device(VkInstance instance);
    VkDevice GetHandle();
    VkPhysicalDevice GetPhysicalDevice();
    VmaAllocator GetAllocator();
    uint32_t GetQueueFamilyIndex();
    VkQueue GetGraphicsQueue();
    void WaitIdle();
    void Destroy();
  private:
    VkQueue graphicsQueue;
    VkDevice device = VK_NULL_HANDLE;
    VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
    uint32_t queueFamilyIndex = 0;
    VmaAllocator allocator;
};

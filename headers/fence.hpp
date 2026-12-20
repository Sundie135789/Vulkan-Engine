#pragma once
#include <vulkan/vulkan.h>
class Fence{
  public:
    Fence(VkDevice device);
    VkFence GetHandle();
    
    void Wait(VkDevice device);
    void Reset(VkDevice device);

    void Destroy(VkDevice device);
  private:
    VkFence fence = VK_NULL_HANDLE;
};

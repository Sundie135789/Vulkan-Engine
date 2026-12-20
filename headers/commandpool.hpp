#pragma once
#include <vulkan/vulkan.h>
class CommandPool{
  public:
    CommandPool(VkDevice device, uint32_t queueFamilyIndex);
    VkCommandPool GetHandle();
    void Destroy(VkDevice device);
  private:
    VkCommandPool commandPool = VK_NULL_HANDLE;
};

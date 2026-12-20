#pragma once
#include <vulkan/vulkan.h>
class CommandBuffer {
  public:
    CommandBuffer(VkDevice device, VkCommandPool commandPool);

    void Reset();
    void Begin();
    void End();

    VkCommandBuffer GetHandle();
  private:
    VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
};

#pragma once
#include <vulkan/vulkan.h>
class PipelineBarrier{
  public:
    static void TransitionImageLayout(VkCommandBuffer commandBuffer, VkImage image, VkImageLayout initial, VkImageLayout target);
};

#pragma once
#include <vulkan/vulkan.h>

class Pipeline{
  public:
    Pipeline(VkDevice device, VkExtent2D swapchainExtent);
    VkPipeline GetHandle();
    VkPipelineBindPoint GetBindPoint();
    VkPipelineLayout GetLayout();
    void Destroy(VkDevice device);
  private:
    VkPipelineBindPoint bindPoint;
    VkPipeline pipeline = VK_NULL_HANDLE;
    VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
};

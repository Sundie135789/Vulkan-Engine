#pragma once
#include <vulkan/vulkan.h>
#include <string>
#include "../vk_mem_alloc.h"
class Texture{
  public:
    Texture(const std::string& path, VkDevice device, VmaAllocator allocator);
    VkImage GetImage();
    VkImageView GetImageView();
    VkSampler GetSampler();
    void Destroy(VkDevice device, VmaAllocator allocator);
  private:
    VkImage image;
    VkImageView imageView;
    VkSampler sampler;
    VmaAllocation allocation;
};


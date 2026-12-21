#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "headers/texture.hpp"
#include <iostream>
Texture::Texture(const std::string& path, VkDevice device, VmaAllocator allocator){
  int width, height, channels;
  unsigned char *data = stbi_load(path.c_str(), &width, &height, &channels , STBI_rgb_alpha);
  if(data == NULL)
    std::cout << "Could not load Texture: " << path << "\n";
  VkImageCreateInfo imageCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .imageType = VK_IMAGE_TYPE_2D,
    .format = VK_FORMAT_R8G8B8A8_SRGB,
    .extent = {
      .width =  static_cast<uint32_t>(width),
      .height = static_cast<uint32_t>(height),
      .depth = 1
    },
    .mipLevels = 1,
    .arrayLayers = 1,
    .samples = VK_SAMPLE_COUNT_1_BIT,
    .tiling = VK_IMAGE_TILING_OPTIMAL,
    .usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
    .queueFamilyIndexCount = 0,
    .pQueueFamilyIndices = nullptr,
    .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
  };
  VmaAllocationCreateInfo allocInfo = {
    .usage = VMA_MEMORY_USAGE_AUTO,
    .requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
  };
  if(vmaCreateImage(allocator, &imageCreateInfo, &allocInfo, &this->image, &this->allocation, nullptr) == VK_SUCCESS)
    std::cout << "Created Texture Image\n";
  VkImageViewCreateInfo imageViewCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .image = image,
    .viewType = VK_IMAGE_VIEW_TYPE_2D,
    .format = VK_FORMAT_R8G8B8A8_SRGB,
    .components = {
      .r = VK_COMPONENT_SWIZZLE_IDENTITY,
      .g = VK_COMPONENT_SWIZZLE_IDENTITY,
      .b = VK_COMPONENT_SWIZZLE_IDENTITY,
      .a = VK_COMPONENT_SWIZZLE_IDENTITY
    },
    .subresourceRange = {
      .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1
    }
  };
  if(vkCreateImageView(device, &imageViewCreateInfo, nullptr, &this->imageView) == VK_SUCCESS)
    std::cout << "Created Texture Image View\n";
  // sampler
  VkSamplerCreateInfo samplerCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .magFilter = VK_FILTER_LINEAR,
    .minFilter = VK_FILTER_LINEAR,
    .mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR,
    .addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT,
    .addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT,
    .addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT,
    .mipLodBias = 0.0f,
    .anisotropyEnable = VK_TRUE,
    .maxAnisotropy = 16.0f,
    .compareEnable = VK_FALSE,
    .compareOp = VK_COMPARE_OP_ALWAYS,
    .minLod = 0.0f,
    .maxLod = VK_LOD_CLAMP_NONE,
    .borderColor = VK_BORDER_COLOR_INT_OPAQUE_BLACK,
    .unnormalizedCoordinates = VK_FALSE
  };
  if(vkCreateSampler(device, &samplerCreateInfo, nullptr, &this->sampler) == VK_SUCCESS){
    std::cout << "Created Texture Sampler\n";
  }

  stbi_image_free(data);
}
VkImage Texture::GetImage(){
  return this->image;
}
VkImageView Texture::GetImageView(){
  return this->imageView;
}
VkSampler Texture::GetSampler(){
  return this->sampler;
}
void Texture::Destroy(VkDevice device, VmaAllocator allocator){
  if(sampler != VK_NULL_HANDLE){
  vkDestroySampler(device, this->sampler, nullptr);
  std::cout << "Destroyed Texture Sampler\n";
  }
  if(imageView != VK_NULL_HANDLE){
  vkDestroyImageView(device, this->imageView, nullptr);
  std::cout << "Destroyed Texture Image View\n";
  }
  if(image != VK_NULL_HANDLE){
  vmaDestroyImage(allocator, this->image, this->allocation);
  std::cout << "Destroyed Texture Image\n";
  }
}

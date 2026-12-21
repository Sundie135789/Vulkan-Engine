#include "headers/swapchain.hpp"
#include "vk_mem_alloc.h"
#include "headers/window.hpp"
#include <vector>
#include <iostream>
Swapchain::Swapchain(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkExtent2D framebufferExtent, VmaAllocator vmaAllocator){
  vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &surfaceCapabilities);
  swapchainExtent = framebufferExtent;
  VkSwapchainCreateInfoKHR swapchainCreateInfo{
    .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
      .pNext = nullptr,
      .flags = 0,
      .surface = surface,
      .minImageCount = surfaceCapabilities.minImageCount + 1,
      .imageFormat = VK_FORMAT_B8G8R8A8_SRGB,
      .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
      .imageExtent = swapchainExtent,
      .imageArrayLayers = 1,
      .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
      .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
      .queueFamilyIndexCount = 0,
      .pQueueFamilyIndices = nullptr,
      .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
      .compositeAlpha =VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
      .presentMode = VK_PRESENT_MODE_IMMEDIATE_KHR,
      .clipped = VK_TRUE,
      .oldSwapchain = VK_NULL_HANDLE
  };
  if(vkCreateSwapchainKHR(device, &swapchainCreateInfo, nullptr, &this->swapchain) == VK_SUCCESS)
    std::cout << "Created Swapchain\n";
  else
    std::cout << "Could not create Swapchain\n";
  imageCount = 0;
  vkGetSwapchainImagesKHR(device, swapchain, &imageCount, nullptr);
  swapchainImages.resize(imageCount);
  vkGetSwapchainImagesKHR(device, swapchain, &imageCount, swapchainImages.data());
  swapchainImageViews.resize(imageCount);
  for(size_t i=0;i<imageCount;i++){
    VkImage image = swapchainImages[i];
    VkImageViewCreateInfo imageViewCreateInfo{
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .image = image,
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = VK_FORMAT_B8G8R8A8_SRGB,
      .components = {
        VK_COMPONENT_SWIZZLE_IDENTITY,
        VK_COMPONENT_SWIZZLE_IDENTITY,
        VK_COMPONENT_SWIZZLE_IDENTITY
      },
      .subresourceRange = {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel = 0,
        .levelCount = 1,
        .baseArrayLayer = 0,
        .layerCount = 1
      }
    };
    if(vkCreateImageView(device, &imageViewCreateInfo, nullptr, &swapchainImageViews[i])==VK_SUCCESS)
      std::cout << "Created Image View: " << i << "\n";
    else
      std::cout << "Could not create Image View " << i << "\n";
  }
  // created imageviews
  VkFormat depthFormat = VK_FORMAT_D32_SFLOAT;
  VkExtent2D extent = swapchainExtent;
  VkImageCreateInfo depthImageCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .imageType = VK_IMAGE_TYPE_2D,
    .format = VK_FORMAT_D32_SFLOAT,
    .extent = {
      static_cast<uint32_t>(swapchainExtent.width),
      static_cast<uint32_t>(swapchainExtent.height),
      1
    },
    .mipLevels = 1,
    .arrayLayers = 1,
    .samples = VK_SAMPLE_COUNT_1_BIT,
    .tiling = VK_IMAGE_TILING_OPTIMAL,
    .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
  };
  VmaAllocationCreateInfo allocInfo{
    .usage = VMA_MEMORY_USAGE_AUTO,
    .requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
  };
  if(vmaCreateImage(vmaAllocator, &depthImageCreateInfo, &allocInfo, &depthImage, &depthAllocation, nullptr) == VK_SUCCESS)
    std::cout << "Created Depth Image\n";
  else
    std::cout << "Could not create Depth Image\n";
  VkImageViewCreateInfo depthImageViewCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .image = this->depthImage,
    .viewType = VK_IMAGE_VIEW_TYPE_2D,
    .format = VK_FORMAT_D32_SFLOAT,
    .subresourceRange = {
      .aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1
    }
  };
  if(vkCreateImageView(device, &depthImageViewCreateInfo, nullptr, &this->depthImageView) == VK_SUCCESS)
    std::cout << "Created Depth Image View\n";
  else
    std::cout << "Could not create Depth Image View\n";
}
void Swapchain::RecreateSwapchain(VkDevice device,VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VmaAllocator vmaAllocator, Camera &mainCamera){
  for(auto& imageView: this->swapchainImageViews){
    vkDestroyImageView(device, imageView, nullptr);
  }
  VkSwapchainKHR oldSwapchain = this->swapchain;
  //vkDestroySwapchainKHR(device, this->swapchain, nullptr); twin dont destroy swapchain, u are lowkey using it in the oldSwapchain optimization
  vkGetPhysicalDeviceSurfaceCapabilitiesKHR(physicalDevice, surface, &surfaceCapabilities);
  if(surfaceCapabilities.currentExtent.width == swapchainExtent.width &&
      surfaceCapabilities.currentExtent.height == swapchainExtent.height)
    return;
      // useless x11 resize notification prevention -> optimization
  this->swapchainExtent = surfaceCapabilities.currentExtent;
  // changing main camera aspect ratio
  mainCamera.SetAspect((float)swapchainExtent.width / (float) swapchainExtent.height);
  VkSwapchainCreateInfoKHR swapchainCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
    .pNext = nullptr,
    .flags = 0,
    .surface = surface,
    .minImageCount = surfaceCapabilities.minImageCount + 1,
    .imageFormat = VK_FORMAT_B8G8R8A8_SRGB,
    .imageColorSpace = VK_COLOR_SPACE_SRGB_NONLINEAR_KHR,
    .imageExtent = swapchainExtent,
    .imageArrayLayers = 1,
    .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
    .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .queueFamilyIndexCount = 0,
    .pQueueFamilyIndices = nullptr,
    .preTransform = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR,
    .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
    .presentMode = VK_PRESENT_MODE_FIFO_KHR,
    .clipped = VK_TRUE,
    .oldSwapchain =oldSwapchain 
  };

  vkCreateSwapchainKHR(device, &swapchainCreateInfo, nullptr, &this->swapchain);
  vkDestroySwapchainKHR(device, oldSwapchain, nullptr);
  // accounting for differing image counts on x11
  imageCount = 0;
  vkGetSwapchainImagesKHR(device, swapchain, &imageCount, nullptr);
  swapchainImages.resize(imageCount);
  vkGetSwapchainImagesKHR(device, swapchain, &imageCount, swapchainImages.data());
  swapchainImageViews.resize(imageCount);
  for(size_t i =0; i<swapchainImageViews.size();i++){
    VkImage image = swapchainImages[i];
    VkImageViewCreateInfo imageViewCreateInfo = {
      .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
      .image = image,
      .viewType = VK_IMAGE_VIEW_TYPE_2D,
      .format = VK_FORMAT_B8G8R8A8_SRGB,
      .components = {
        VK_COMPONENT_SWIZZLE_IDENTITY,
        VK_COMPONENT_SWIZZLE_IDENTITY,
        VK_COMPONENT_SWIZZLE_IDENTITY
      },
      .subresourceRange = {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel = 0,
        .levelCount = 1,
        .baseArrayLayer = 0,
        .layerCount = 1
      }
    };
    vkCreateImageView(device, &imageViewCreateInfo, nullptr, &swapchainImageViews[i]);
  }
  // destroying depth related
  vkDestroyImageView(device, depthImageView, nullptr);
  vmaDestroyImage(vmaAllocator, depthImage, depthAllocation);
  VkFormat depthFormat = VK_FORMAT_D32_SFLOAT;
  VkExtent2D extent = swapchainExtent;
  VkImageCreateInfo depthImageCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .imageType = VK_IMAGE_TYPE_2D,
    .format = VK_FORMAT_D32_SFLOAT,
    .extent = {
      static_cast<uint32_t>(swapchainExtent.width),
      static_cast<uint32_t>(swapchainExtent.height),
      1
    },
    .mipLevels = 1,
    .arrayLayers = 1,
    .samples = VK_SAMPLE_COUNT_1_BIT,
    .tiling = VK_IMAGE_TILING_OPTIMAL,
    .usage = VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
    .sharingMode = VK_SHARING_MODE_EXCLUSIVE,
    .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED
  };
  VmaAllocationCreateInfo allocInfo{
    .usage = VMA_MEMORY_USAGE_AUTO,
    .requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
  };
  
  vmaCreateImage(vmaAllocator, &depthImageCreateInfo, &allocInfo, &depthImage, &depthAllocation, nullptr);
  VkImageViewCreateInfo depthImageViewCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .image = this->depthImage,
    .viewType = VK_IMAGE_VIEW_TYPE_2D,
    .format = VK_FORMAT_D32_SFLOAT,
    .subresourceRange = {
      .aspectMask = VK_IMAGE_ASPECT_DEPTH_BIT,
      .baseMipLevel = 0,
      .levelCount = 1,
      .baseArrayLayer = 0,
      .layerCount = 1
    }
  };
  vkCreateImageView(device, &depthImageViewCreateInfo, nullptr, &this->depthImageView);
}
uint32_t Swapchain::AcquireNextImage(VkDevice device, VkSemaphore imageAvailableSemaphore){
  if(swapchain != VK_NULL_HANDLE && device != VK_NULL_HANDLE){
    uint32_t imageIndex;
    if(vkAcquireNextImageKHR(device, this->swapchain, UINT64_MAX, imageAvailableSemaphore, VK_NULL_HANDLE, &imageIndex) != VK_ERROR_OUT_OF_DATE_KHR)
      return imageIndex;
    else
      return UINT32_MAX;
  }
  return -1;
}
VkSwapchainKHR Swapchain::GetHandle(){
  return this->swapchain;
}
VkSurfaceCapabilitiesKHR Swapchain::GetSurfaceCapabilities(){
  return this->surfaceCapabilities;
}
VkImage Swapchain::GetImage(size_t imageIndex){
  if(imageIndex < swapchainImages.size())
    return swapchainImages[imageIndex];
  return VK_NULL_HANDLE;
}
VkImageView Swapchain::GetImageView(size_t imageIndex){
  if(imageIndex < swapchainImageViews.size())
    return swapchainImageViews[imageIndex];
  return VK_NULL_HANDLE;
}
uint32_t Swapchain::GetImageCount(){
  return this->imageCount;
}
VkExtent2D Swapchain::GetExtent(){
  return this->swapchainExtent;
}
VkImage Swapchain::GetDepthImage(){
  return this->depthImage;
}
VkImageView Swapchain::GetDepthImageView(){
  return this->depthImageView;
}
void Swapchain::Destroy(VkDevice device, VmaAllocator vmaAllocator){
  for(size_t i=0;i<swapchainImageViews.size();i++){
    if(swapchainImageViews[i] != VK_NULL_HANDLE){
      vkDestroyImageView(device, swapchainImageViews[i], nullptr);
      swapchainImageViews[i] = VK_NULL_HANDLE;
      std::cout << "Destroyed Image View: " << i << "\n";
    }
  }
  if(swapchain != VK_NULL_HANDLE){
    vkDeviceWaitIdle(device);
    vkDestroySwapchainKHR(device, swapchain, nullptr);
    swapchain = VK_NULL_HANDLE;
    std::cout << "Destroyed Swapchain\n";
  }
  if(depthImageView != VK_NULL_HANDLE){
    vkDestroyImageView(device, depthImageView, nullptr);
    depthImageView = VK_NULL_HANDLE;
    std::cout << "Destroyed Depth Image View\n";
  }
  if(depthImage != VK_NULL_HANDLE && depthAllocation != VK_NULL_HANDLE){
    vmaDestroyImage(vmaAllocator, depthImage, depthAllocation);
    depthImage = VK_NULL_HANDLE;
    depthAllocation = VK_NULL_HANDLE;
    std::cout << "Destroyed Depth Image\n";
  }
}

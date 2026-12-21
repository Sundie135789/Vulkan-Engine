#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include "../vk_mem_alloc.h"
#include "camera.hpp"
class Swapchain{
  public:
    Swapchain(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface,VkExtent2D framebufferExtent,VmaAllocator vmaAllocator);
    VkSwapchainKHR GetHandle();
    VkSurfaceCapabilitiesKHR GetSurfaceCapabilities();
    VkImage GetImage(size_t imageIndex);
    VkImageView GetImageView(size_t imageIndex);
    VkExtent2D GetExtent();
    VkImage GetDepthImage();
    VkImageView GetDepthImageView();
    void RecreateSwapchain(VkDevice device, VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VmaAllocator vmaAllocator, Camera &mainCamera);
    uint32_t GetImageCount();
    uint32_t AcquireNextImage(VkDevice device, VkSemaphore imageAvailableSemaphore);
    void Destroy(VkDevice device, VmaAllocator vmaAllocator);
  private:
    uint32_t imageCount;
    VkExtent2D swapchainExtent;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkSurfaceCapabilitiesKHR surfaceCapabilities;
    std::vector<VkImageView> swapchainImageViews;
    std::vector<VkImage> swapchainImages;

    VkImage depthImage = VK_NULL_HANDLE;
    VkImageView depthImageView = VK_NULL_HANDLE;
    VmaAllocation depthAllocation = VK_NULL_HANDLE;
};

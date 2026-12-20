#pragma once
#include <vector>
#include <vulkan/vulkan.h>
class Semaphore{
  public:
    Semaphore(VkDevice device);
    uint32_t AcquireNextImage(VkDevice device, VkSemaphore imageAvailableSemaphore);
    void Destroy(VkDevice device);
    VkSemaphore GetHandle();
    static std::vector<Semaphore> CreateSemaphores(VkDevice device, uint32_t count);
    static void DestroySemaphores(VkDevice device, std::vector<Semaphore> renderFinishedSemaphores);
  private:
    VkSemaphore semaphore = VK_NULL_HANDLE;
};

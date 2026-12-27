#pragma once
#include <vulkan/vulkan.h>
#include "camera.hpp"
#include "car.hpp"
class Renderer{
  public :
    static void BeginRendering(VkCommandBuffer commandBuffer, VkExtent2D swapchainExtent, VkImageView imageView, VkImageView depthImageView);
    static void DrawMesh(VkCommandBuffer commandBuffer,VkPipeline pipeline, VkPipelineLayout pipelineLayout,
        VkPipelineBindPoint bindPoint, VkBuffer vertexBuffer,VkBuffer indexBuffer, 
        VkExtent2D swapchainExtent, int vertexCount, Camera mainCamera, Car* car);
    static void SubmitQueue(VkCommandBuffer commandBuffer, VkSemaphore imageAvailableSemaphore, VkSemaphore renderFinishedSemaphore,
        VkQueue queue, VkFence inFlightFence);
    static VkResult PresentQueue(VkQueue queue, VkSemaphore renderFinishedSemaphore, VkSwapchainKHR swapchain, uint32_t imageIndex);
    static void EndRendering(VkCommandBuffer commandBuffer);
  private:
    float nearPlane = 0.1f;
    float farPlane = 100.0f;
};

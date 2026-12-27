#define GLM_FORCE_RADIANS
#include "headers/instance.hpp"
#include "headers/window.hpp"
#include "headers/device.hpp"
#include "headers/surface.hpp"
#include "headers/swapchain.hpp"
#include "headers/pipeline.hpp"
#include "headers/shader.hpp"
#include "headers/commandpool.hpp"
#include "headers/commandbuffer.hpp"
#include "headers/fence.hpp"
#include "headers/semaphore.hpp"
#include "headers/buffer.hpp"
#include "headers/pipelinebarrier.hpp"
#include "headers/renderer.hpp"
#include "headers/model.hpp"
#include "headers/camera.hpp"
#include "headers/car.hpp"
// rear tire anchored, about to add steering enum
// // move car rendering to car.Render function instead of giving that to general renderer
int main(){
  Window window(1600, 900, "Vulkan Renderer");
  Instance instance("Learning-x64",true);
  Device device(instance.GetHandle());
  Surface surface(instance.GetHandle(), window.GetHandle());
  Swapchain swapchain(device.GetHandle(), device.GetPhysicalDevice(), surface.GetHandle(), window.GetFramebufferExtent(), device.GetAllocator());
  Pipeline pipeline(device.GetHandle(), swapchain.GetExtent());
  CommandPool pool(device.GetHandle(), device.GetQueueFamilyIndex());
  CommandBuffer commandBuffer(device.GetHandle(), pool.GetHandle());
  Fence inFlightFence(device.GetHandle());
  Semaphore imageAvailableSemaphore(device.GetHandle());
  std::vector<Semaphore> renderFinishedSemaphores = Semaphore::CreateSemaphores(device.GetHandle(), swapchain.GetImageCount());
  std::vector<float> vertices;
  std::vector<unsigned int> indices;
  Model::LoadModel("assets/American_Muscle.glb", vertices, indices);
  

  Buffer vertexBuffer(device.GetAllocator(), vertices, vertices.size() * sizeof(float), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT);
  Buffer indexBuffer(device.GetAllocator(), indices, indices.size() * sizeof(unsigned int) ,VK_BUFFER_USAGE_INDEX_BUFFER_BIT);
  Camera mainCamera({0.0f, 0.85f, 3.2f}, {0.0f, -0.85f, -3.2f}, swapchain.GetExtent());
  Car car;
  window.ShowWindow();
  double lastTime = window.GetTime(), deltaTime;
  while(!window.ShouldClose()){
    window.PollEvents();
    deltaTime = window.CalculateDeltaTime(lastTime);
    car.Update(window.GetHandle(), deltaTime);
    inFlightFence.Wait(device.GetHandle());
    uint32_t imageIndex = swapchain.AcquireNextImage(device.GetHandle(), imageAvailableSemaphore.GetHandle());
    if(imageIndex == UINT32_MAX){
      device.WaitIdle();
      swapchain.RecreateSwapchain(device.GetHandle(), device.GetPhysicalDevice(), surface.GetHandle(), device.GetAllocator(), mainCamera);
      continue;
    }
    VkSemaphore renderFinishedSemaphore = renderFinishedSemaphores[imageIndex].GetHandle();
    commandBuffer.Reset();
    commandBuffer.Begin();
    PipelineBarrier::TransitionImageLayout(commandBuffer.GetHandle(),
        swapchain.GetImage(imageIndex), 
        VK_IMAGE_LAYOUT_UNDEFINED,
        VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    PipelineBarrier::TransitionImageLayout(commandBuffer.GetHandle(),
        swapchain.GetDepthImage(),
        VK_IMAGE_LAYOUT_UNDEFINED,
        VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL
        );
    Renderer::BeginRendering(commandBuffer.GetHandle(), swapchain.GetExtent(), swapchain.GetImageView(imageIndex), swapchain.GetDepthImageView());
    Renderer::DrawMesh(commandBuffer.GetHandle(),
        pipeline.GetHandle(), 
        pipeline.GetLayout(),
        pipeline.GetBindPoint(),
        vertexBuffer.GetHandle(), 
        indexBuffer.GetHandle(),
        swapchain.GetExtent(), 
        indices.size(),
        mainCamera,
        car
        );

    Renderer::EndRendering(commandBuffer.GetHandle());
    PipelineBarrier::TransitionImageLayout(commandBuffer.GetHandle(),
        swapchain.GetImage(imageIndex),
        VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    commandBuffer.End();
    inFlightFence.Reset(device.GetHandle());
    Renderer::SubmitQueue(commandBuffer.GetHandle(),
        imageAvailableSemaphore.GetHandle(),
        renderFinishedSemaphore,
        device.GetGraphicsQueue(),
        inFlightFence.GetHandle());
    if(Renderer::PresentQueue(device.GetGraphicsQueue(),
        renderFinishedSemaphore,
        swapchain.GetHandle(),
        imageIndex) != VK_SUCCESS){
      device.WaitIdle();
      swapchain.RecreateSwapchain(device.GetHandle(), device.GetPhysicalDevice(), surface.GetHandle(), device.GetAllocator(), mainCamera);
    }
	}	
  device.WaitIdle();
  vertexBuffer.Destroy(device.GetAllocator());
  indexBuffer.Destroy(device.GetAllocator());
  imageAvailableSemaphore.Destroy(device.GetHandle());
  Semaphore::DestroySemaphores(device.GetHandle(), renderFinishedSemaphores);
  inFlightFence.Destroy(device.GetHandle());
  pool.Destroy(device.GetHandle());
  pipeline.Destroy(device.GetHandle());
  swapchain.Destroy(device.GetHandle(), device.GetAllocator());
  surface.Destroy(instance.GetHandle());
  device.Destroy();
  instance.Destroy();
  window.Destroy();
	return 0;
}


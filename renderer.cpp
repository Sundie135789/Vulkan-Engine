#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include "headers/renderer.hpp"
#include "headers/pushconstants.hpp"
#include "headers/car.hpp"
#include "headers/camera.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#define MODEL_SCALE_CONSTANT 0.5f
void Renderer::BeginRendering(VkCommandBuffer commandBuffer, VkExtent2D swapchainExtent, VkImageView imageView, VkImageView depthImageView){
  if(commandBuffer != VK_NULL_HANDLE){
    VkRenderingAttachmentInfo colorAttachment = {
      .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
      .pNext = nullptr,
      .imageView = imageView,
      .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
      .resolveMode = VK_RESOLVE_MODE_NONE,
      .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
      .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
      .clearValue = {.color = {{0.0f, 0.0f, 0.0f, 1.0f}}},
    };
    VkRenderingAttachmentInfo depthAttachment = {
      .sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
      .pNext = nullptr,
      .imageView = depthImageView,
      .imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL,
      .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
      .storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
      .clearValue = {
        .depthStencil = { 1.0f, 0}
      }
    };
    VkRenderingInfo renderingInfo = {
      .sType = VK_STRUCTURE_TYPE_RENDERING_INFO,
      .pNext = nullptr,
      .flags = 0,
      .renderArea = {
        .offset = {0,0}, .extent = swapchainExtent
      },
      .layerCount = 1,
      .viewMask = 0,
      .colorAttachmentCount = 1,
      .pColorAttachments = &colorAttachment,
      .pDepthAttachment = &depthAttachment
    };
    vkCmdBeginRendering(commandBuffer, &renderingInfo);
  }
}
void Renderer::DrawMesh(VkCommandBuffer commandBuffer, VkPipeline pipeline, VkPipelineLayout pipelineLayout,
    VkPipelineBindPoint bindPoint, VkBuffer vertexBuffer,VkBuffer indexBuffer, VkExtent2D swapchainExtent, int vertexCount, Camera mainCamera, Car* car){
  glm::mat4 view, projection, model;
  if(car != nullptr){
  const glm::vec3 rearWheelOffset = {0.0f, 0.0f, 1.64f};
   model = glm::translate(glm::mat4(1.0f), car->GetPosition());
  model = glm::rotate(model, glm::radians(car->GetYaw()), glm::vec3(0.0f, 1.0f, 0.0f));
  model = glm::scale(model, glm::vec3(MODEL_SCALE_CONSTANT));
  model = glm::translate(model, -rearWheelOffset);
  view = mainCamera.GetViewMatrix();
  projection = mainCamera.GetProjectionMatrix();
  }else {
    // general rendering, only when we actually ARE rendering something other than a car.
  }
  glm::mat4 mvp = projection * view * model;
  VkViewport viewport = {
    .x = 0.0f,
    .y = static_cast<float>(swapchainExtent.height),
    .width = static_cast<float>(swapchainExtent.width),
    .height = -static_cast<float>(swapchainExtent.height),
    .minDepth = 0.0f,
    .maxDepth = 1.0f
  };
  VkRect2D scissor = {
    .offset = {0,0},
    .extent = swapchainExtent
  };
  PushConstants pushConstants{};
  pushConstants.mvp = mvp;
  pushConstants.model = model;
  pushConstants.lightDir = glm::normalize(glm::vec3(0.5f, 1.0f, 0.7f));

  VkDeviceSize offset = 0;
  vkCmdBindPipeline(commandBuffer, bindPoint, pipeline);
  vkCmdPushConstants(commandBuffer, pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT, 0, static_cast<uint32_t>(sizeof(PushConstants)), &pushConstants);
  vkCmdSetViewport(commandBuffer, 0, 1, &viewport);
  vkCmdSetScissor(commandBuffer, 0, 1, &scissor);
  vkCmdBindVertexBuffers(commandBuffer, 0, 1, &vertexBuffer, &offset);
  vkCmdBindIndexBuffer(commandBuffer, indexBuffer, 0,  VK_INDEX_TYPE_UINT32);
  vkCmdDrawIndexed(commandBuffer, static_cast<unsigned int>(vertexCount), 1, 0, 0, 0);
}
void Renderer::SubmitQueue(VkCommandBuffer commandBuffer, 
    VkSemaphore imageAvailableSemaphore,
    VkSemaphore renderFinishedSemaphore,
    VkQueue queue,
    VkFence inFlightFence){

  VkPipelineStageFlags dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
  VkSubmitInfo submitInfo = {
    .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
    .pNext = nullptr,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &imageAvailableSemaphore,
    .pWaitDstStageMask = &dstStageMask,
    .commandBufferCount = 1,
    .pCommandBuffers = &commandBuffer,
    .signalSemaphoreCount = 1,
    .pSignalSemaphores = &renderFinishedSemaphore 
  };
  vkQueueSubmit(queue, 1, &submitInfo, inFlightFence);
}
VkResult Renderer::PresentQueue(VkQueue queue, VkSemaphore renderFinishedSemaphore, VkSwapchainKHR swapchain, uint32_t imageIndex){
  VkPresentInfoKHR presentInfo = {
    .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
    .pNext = nullptr,
    .waitSemaphoreCount = 1,
    .pWaitSemaphores = &renderFinishedSemaphore,
    .swapchainCount = 1,
    .pSwapchains = &swapchain,
    .pImageIndices = &imageIndex,
    .pResults = nullptr
  };
  return vkQueuePresentKHR(queue, &presentInfo);
}
void Renderer::EndRendering(VkCommandBuffer commandBuffer){
  if(commandBuffer != VK_NULL_HANDLE)
    vkCmdEndRendering(commandBuffer);
}

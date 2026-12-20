#include "headers/pipeline.hpp"
#include "headers/shader.hpp"
#include "headers/pushconstants.hpp"
#include <iostream>
#include <vector>
#include <array>
Pipeline::Pipeline(VkDevice device, VkExtent2D swapchainExtent){
  this->bindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
  Shader vertex(device, "vertex.spv");
  Shader fragment(device, "fragment.spv");
  std::vector<VkPipelineShaderStageCreateInfo> shaderStageCreateInfos = {
    {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .stage = VK_SHADER_STAGE_VERTEX_BIT,
      .module = vertex.GetHandle(),
      .pName = "main",
      .pSpecializationInfo = nullptr
    },
    {
      .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
      .pNext = nullptr,
      .flags = 0,
      .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
      .module = fragment.GetHandle(),
      .pName = "main",
      .pSpecializationInfo = nullptr
    }
  };
  VkPushConstantRange pushConstantRange = {
    .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
    .offset = 0,
    .size = static_cast<uint32_t>(sizeof(PushConstants))
  };
  VkPipelineLayoutCreateInfo pipelineLayoutCreateInfo  = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .setLayoutCount = 0,
    .pSetLayouts = nullptr,
    .pushConstantRangeCount = 1,
    .pPushConstantRanges = &pushConstantRange 
  };
  if(vkCreatePipelineLayout(device, &pipelineLayoutCreateInfo, NULL, &pipelineLayout) == VK_SUCCESS)
    std::cout << "Created Pipeline Layout\n";
  else
    std::cout << "Could not create Pipeline Layout\n";
  std::vector<VkVertexInputBindingDescription> vertexInputBindingDescriptions = {
    {
      .binding = 0,
      .stride = 9*sizeof(float),
      .inputRate = VK_VERTEX_INPUT_RATE_VERTEX
    }
  };
  std::vector<VkVertexInputAttributeDescription> vertexAttributeDescriptions = {
    {
      .location = 0,
      .binding = 0,
      .format = VK_FORMAT_R32G32B32_SFLOAT,
      .offset = 0
    },
    {
      .location = 1,
      .binding = 0,
      .format = VK_FORMAT_R32G32B32_SFLOAT,
      .offset = 3 *sizeof(float)
    },
    {
      .location = 2,
      .binding = 0,
      .format = VK_FORMAT_R32G32B32_SFLOAT,
      .offset = 6*sizeof(float)
    }
  };
  VkPipelineVertexInputStateCreateInfo vertexInputStateCreateInfo{
    .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .vertexBindingDescriptionCount = static_cast<uint32_t>(vertexInputBindingDescriptions.size()),
    .pVertexBindingDescriptions = vertexInputBindingDescriptions.data(),
    .vertexAttributeDescriptionCount = static_cast<uint32_t>(vertexAttributeDescriptions.size()),
    .pVertexAttributeDescriptions = vertexAttributeDescriptions.data()
  };
  VkPipelineInputAssemblyStateCreateInfo inputAssemblyStateCreateInfo{
    .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
    .primitiveRestartEnable = VK_FALSE
  };

    VkPipelineViewportStateCreateInfo viewportStateCreateInfo{
    .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
    .viewportCount = 1,
    .scissorCount = 1
  };
  std::array<VkDynamicState, 2> dynamicStates = {
    VK_DYNAMIC_STATE_VIEWPORT,
    VK_DYNAMIC_STATE_SCISSOR
  };
  VkPipelineDynamicStateCreateInfo dynamicStateCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
    .pDynamicStates = dynamicStates.data()
  };
  VkPipelineRasterizationStateCreateInfo rasterizationStateCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .depthClampEnable = VK_FALSE,
    .rasterizerDiscardEnable = VK_FALSE,
    .polygonMode = VK_POLYGON_MODE_FILL,
    .cullMode = VK_CULL_MODE_BACK_BIT,
    .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
    .depthBiasEnable = VK_FALSE,
    .depthBiasConstantFactor = 0.0f,
    .depthBiasClamp = 0.0f,
    .depthBiasSlopeFactor = 0.0f,
    .lineWidth = 1.0f
  };
  VkPipelineMultisampleStateCreateInfo multiSampleStateCreateInfo{
    .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
    .sampleShadingEnable = VK_FALSE,
    .minSampleShading = 0.0f,
    .pSampleMask = nullptr,
    .alphaToCoverageEnable = VK_FALSE,
    .alphaToOneEnable = VK_FALSE
  };
  VkPipelineColorBlendAttachmentState colorBlendAttachment = {
    .blendEnable = VK_FALSE,
    .colorWriteMask = VK_COLOR_COMPONENT_R_BIT |
                      VK_COLOR_COMPONENT_G_BIT | 
                      VK_COLOR_COMPONENT_B_BIT | 
                      VK_COLOR_COMPONENT_A_BIT 
  };
  VkPipelineColorBlendStateCreateInfo colorBlendStateCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
    .pNext = nullptr,
    .flags = 0,
    .logicOpEnable = VK_FALSE,
    .attachmentCount = 1,
    .pAttachments = &colorBlendAttachment,
    .blendConstants = {0.0f, 0.0f, 0.0f, 0.0f}
  };
  VkFormat colorAttachmentFormat = VK_FORMAT_B8G8R8A8_SRGB;
  VkPipelineRenderingCreateInfo pipelineRenderingCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO,
    .pNext = nullptr,
    .viewMask = 0,
    .colorAttachmentCount = 1,
    .pColorAttachmentFormats = &colorAttachmentFormat,
    .depthAttachmentFormat = VK_FORMAT_D32_SFLOAT,
    .stencilAttachmentFormat = VK_FORMAT_UNDEFINED
  };
  VkPipelineDepthStencilStateCreateInfo depthStencilStateCreateInfo = {
    .sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO,
    .depthTestEnable = VK_TRUE,
    .depthWriteEnable = VK_TRUE,
    .depthCompareOp = VK_COMPARE_OP_LESS,
    .depthBoundsTestEnable = VK_FALSE,
    .stencilTestEnable = VK_FALSE
  };
  VkGraphicsPipelineCreateInfo graphicsPipelineCreateInfo{
    .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
    .pNext = &pipelineRenderingCreateInfo,
    .flags= 0,
    .stageCount = 2,
    .pStages = shaderStageCreateInfos.data(),
    .pVertexInputState = &vertexInputStateCreateInfo,
    .pInputAssemblyState = &inputAssemblyStateCreateInfo,
    .pTessellationState = nullptr,
    .pViewportState = &viewportStateCreateInfo,
    .pRasterizationState = &rasterizationStateCreateInfo,
    .pMultisampleState = &multiSampleStateCreateInfo,
    .pDepthStencilState = &depthStencilStateCreateInfo,
    .pColorBlendState = &colorBlendStateCreateInfo,
    .pDynamicState =  &dynamicStateCreateInfo,
    .layout = pipelineLayout,
    .renderPass = VK_NULL_HANDLE,
    .subpass = 0,
    .basePipelineHandle = VK_NULL_HANDLE,
    .basePipelineIndex = -1
  };
  if(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, (uint32_t)1, &graphicsPipelineCreateInfo, nullptr, &this->pipeline) == VK_SUCCESS)
    std::cout << "Created Graphics Pipeline\n";
  else
    std::cout << "Could not create Graphics Pipeline\n";
  vertex.Destroy(device);
  fragment.Destroy(device);
  }

VkPipeline Pipeline::GetHandle(){
  return this->pipeline;
}
VkPipelineBindPoint Pipeline::GetBindPoint(){
  return this->bindPoint;
}
VkPipelineLayout Pipeline::GetLayout(){
  return this->pipelineLayout;
}
void Pipeline::Destroy(VkDevice device){
  if(pipeline != VK_NULL_HANDLE){
    vkDestroyPipeline(device, pipeline, nullptr);
    pipeline = VK_NULL_HANDLE;
    std::cout << "Destroyed Graphics Pipeline\n";
  }
  if(pipelineLayout != VK_NULL_HANDLE){
    vkDestroyPipelineLayout(device, pipelineLayout, nullptr);
    pipelineLayout = VK_NULL_HANDLE;
    std::cout << "Destroyed Pipeline Layout\n";
  }
}

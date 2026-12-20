#include <iostream>
#include <vector>
#include <cstring>
#include "headers/buffer.hpp"
Buffer::Buffer(VmaAllocator allocator, std::vector<float> &vertices, VkDeviceSize size, VkBufferUsageFlagBits usage){
  this->usage = usage;
  VkBufferCreateInfo bufferInfo = {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
    .size = size,
    .usage = usage,
  };
  VmaAllocationCreateInfo allocCreateInfo = {
    .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | 
      VMA_ALLOCATION_CREATE_MAPPED_BIT,
    .usage = VMA_MEMORY_USAGE_AUTO
  };
  VmaAllocationInfo allocInfo{};
  vmaCreateBuffer(allocator, &bufferInfo, &allocCreateInfo, &buffer, &allocation, &allocInfo);
  std::memcpy(allocInfo.pMappedData, vertices.data(), bufferInfo.size);
  std::cout << ((usage == VK_BUFFER_USAGE_VERTEX_BUFFER_BIT) ? "Created Vertex Buffer\n" : "Created Index Buffer\n");
}
Buffer::Buffer(VmaAllocator allocator, std::vector<unsigned int> &indices, VkDeviceSize size, VkBufferUsageFlagBits usage){
  this->usage = usage;
  VkBufferCreateInfo bufferInfo = {
    .sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,
    .size = size,
    .usage = usage,
  };
  VmaAllocationCreateInfo allocCreateInfo = {
    .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT | 
      VMA_ALLOCATION_CREATE_MAPPED_BIT,
    .usage = VMA_MEMORY_USAGE_AUTO
  };
  VmaAllocationInfo allocInfo{};
  vmaCreateBuffer(allocator, &bufferInfo, &allocCreateInfo, &buffer, &allocation, &allocInfo);
  std::memcpy(allocInfo.pMappedData, indices.data(), bufferInfo.size);
  std::cout << ((usage == VK_BUFFER_USAGE_VERTEX_BUFFER_BIT) ? "Created Vertex Buffer\n" : "Created Index Buffer\n");
}
VkBuffer Buffer::GetHandle(){
  return this->buffer;
}
void Buffer::Destroy(VmaAllocator allocator){
  if(buffer != VK_NULL_HANDLE){
    vmaDestroyBuffer(allocator, buffer, allocation);
    std::cout << ((usage == VK_BUFFER_USAGE_VERTEX_BUFFER_BIT) ? "Destroyed Vertex Buffer\n" : "Destroyed Index Buffer\n");
  }
}


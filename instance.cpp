#include "headers/instance.hpp"
#include <iostream>
#include <vector>
#include <GLFW/glfw3.h>
Instance::Instance(const std::string& appName, bool enableValidation) : appName(appName), enableValidation(enableValidation){
  std::vector<const char*> validationLayers;
	if(enableValidation){
    validationLayers = {
		"VK_LAYER_KHRONOS_validation"
	  };
  }
  uint32_t extensionCount;
	const char** extensions = glfwGetRequiredInstanceExtensions(&extensionCount);
	VkApplicationInfo appInfo{
		.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
		.pNext = nullptr,
		.pApplicationName = appName.c_str(), 
		.applicationVersion = VK_MAKE_API_VERSION(0,1,0,0),
		.pEngineName = "Engine",
		.engineVersion = VK_MAKE_API_VERSION(0,1,0,0),
		.apiVersion = VK_API_VERSION_1_3
	};
	VkInstanceCreateInfo instanceCreateInfo = {
		.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
		.pNext = nullptr,
		.flags = 0,
		.pApplicationInfo = &appInfo,
		.enabledExtensionCount = extensionCount,
		.ppEnabledExtensionNames = extensions
	};
  instanceCreateInfo.enabledLayerCount = enableValidation ? static_cast<uint32_t>(validationLayers.size()) : (uint32_t)0;
  instanceCreateInfo.ppEnabledLayerNames = enableValidation ? validationLayers.data() : nullptr;
	if(vkCreateInstance(&instanceCreateInfo, nullptr, &instance) == VK_SUCCESS)
		std::cout << "Created Instance \n";
	else
		std::cout << "Couldn't create Instance\n";
}
void Instance::Destroy(){
  if(instance != VK_NULL_HANDLE){
    vkDestroyInstance(instance, nullptr);
    instance = VK_NULL_HANDLE;
    std::cout << "Destroyed Instance\n";
  }
}
VkInstance Instance::GetHandle(){
  return this->instance;
}

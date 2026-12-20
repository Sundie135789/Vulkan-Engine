#pragma once
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
struct PushConstants{
  glm::mat4 mvp;
  glm::mat4 model;
  alignas(16) glm::vec3 lightDir;
};


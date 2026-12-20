#pragma once
#include <vector>
#include <string>
class Model{
  public:
    static void LoadModel(const std::string& filepath, std::vector<float>& vertices, std::vector<unsigned int>& indices);
};

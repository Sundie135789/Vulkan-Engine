#include "headers/model.hpp"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <vector>
#include <iostream>
#include <string>
#include <cfloat>
#include <glm/glm.hpp>
void Model::LoadModel(const std::string& filepath, std::vector<float>& vertices, std::vector<unsigned int>& indices){
  vertices.clear();
  indices.clear();
  Assimp::Importer importer;
  const aiScene* scene = importer.ReadFile(
      filepath,
      aiProcess_Triangulate |
      aiProcess_JoinIdenticalVertices | 
      aiProcess_PreTransformVertices |
      aiProcess_GenSmoothNormals
      );
  if(!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode){
    std::cerr << "Assimp error: " << importer.GetErrorString() << std::endl;
    return;
  }
  unsigned int baseVertexOffset = 0;
  for(unsigned int m = 0; m<scene->mNumMeshes;m++){
    const aiMesh* mesh = scene->mMeshes[m];
    for(unsigned int i =0;i<mesh->mNumVertices;i++){
      vertices.push_back(mesh->mVertices[i].x);
      vertices.push_back(mesh->mVertices[i].y);
      vertices.push_back(mesh->mVertices[i].z);
      vertices.push_back(mesh->mNormals[i].x);
      vertices.push_back(mesh->mNormals[i].y);
      vertices.push_back(mesh->mNormals[i].z);
      vertices.push_back(0.7f);
      vertices.push_back(0.7f);
      vertices.push_back(0.7f);
    }
    for(unsigned int i=0;i<mesh->mNumFaces;i++){
      const aiFace& face = mesh->mFaces[i];
      for(unsigned int j=0;j<face.mNumIndices;j++)
        indices.push_back(baseVertexOffset + face.mIndices[j]);
    }
  baseVertexOffset += mesh->mNumVertices;
}
int stride = 9;
glm::vec3 minB(FLT_MAX), maxB(-FLT_MAX);
for (size_t i = 0; i < vertices.size(); i += stride) {
    glm::vec3 pos(vertices[i], vertices[i + 1], vertices[i + 2]);
    minB = glm::min(minB, pos);
    maxB = glm::max(maxB, pos);
}
glm::vec3 size = maxB - minB;
std::cout << "Car size: " << size.x << ", " << size.y << ", " << size.z << "\n";
}

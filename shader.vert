#version 450 
layout(location = 0) in vec3 inPosition;
layout (location = 1) in vec3 inNormal;
layout(location = 2) in vec3 inColor;

layout(location = 1) out vec3 Color;
layout (location = 2) out vec3 Normal;
layout(location = 3) out vec3 LightDir;
layout(push_constant) uniform PushConstants {
  mat4 mvp;
  mat4 model;
  vec3 lightDir;
};
void main(){
  gl_Position = mvp * vec4(inPosition, 1.0);
  Color = inColor;
  // basically multiply normal by model matrix for accurate lighting,
  mat3 normalMatrix = transpose(inverse(mat3(model)));
  Normal = normalize(normalMatrix * inNormal);
  LightDir = lightDir;
}

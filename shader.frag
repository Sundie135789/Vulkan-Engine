#version 450
layout (location=1) in vec3 Color;
layout (location = 2) in vec3 Normal;
layout(location = 3) in vec3 LightDir;

layout (location = 0) out vec4 outColor;
void main(){
  vec3 ambient = 0.1 * Color;
  float diff = max(dot(normalize(Normal), LightDir), 0.0);
  vec3 diffuse = diff * Color;
  vec3 light = ambient + diffuse;
  outColor = vec4(light, 1.0);
}

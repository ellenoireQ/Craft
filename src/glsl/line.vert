#version 330 core
layout (location = 0) in vec3 linePos;

void main(){
  gl_Position = vec4(linePos, 1.0);
}

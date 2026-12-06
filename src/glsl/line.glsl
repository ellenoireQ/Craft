#version 330 core

#ifdef VERTEX_SHADER
layout (location = 0) in vec3 linePos;
uniform mat4 uViewProj;

void main(){
  gl_Position = uViewProj * vec4(linePos, 1.0);
}
#endif

#ifdef FRAGMENT_SHADER
out vec4 FragColor;

void main() {
    FragColor = vec4(0.0, 0.0, 0.0, 0.0);
}
#endif

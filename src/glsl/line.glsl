#version 330 core

#ifdef VERTEX_SHADER
layout (location = 0) in vec3 linePos;
uniform mat4 uViewProj;

void main(){
  gl_Position = uViewProj * vec4(linePos, 1.0);
}
#endif

#ifdef FRAGMENT_SHADER
uniform vec4 uFragColor;
out vec4 FragColor;

void main() {
  FragColor = (uFragColor == vec4(0.0))
          ? vec4(1.0, 0.5, 0.2, 1.0)
          : uFragColor;
}
#endif

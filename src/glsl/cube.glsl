#version 330 core

#ifdef VERTEX_SHADER
layout (location = 0) in vec3 aPos;
uniform vec2 offsetCube;
uniform float sizeCube;
uniform mat4 uViewProj;

void main()
{
      gl_Position = uViewProj * vec4(aPos * sizeCube + vec3(offsetCube, 0.0), 1.0);
}
#endif

#ifdef FRAGMENT_SHADER
out vec4 FragColor;

void main()
{
    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);
}
#endif

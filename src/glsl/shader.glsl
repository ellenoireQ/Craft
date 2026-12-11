#version 330 core

#ifdef VERTEX_SHADER
layout (location = 0) in vec3 aPos;
uniform vec2 offset;
uniform float size;
uniform mat4 uViewProj;

void main()
{
   gl_Position = uViewProj * vec4(aPos * size + vec3(offset, 0.0), 1.0);
}
#endif

#ifdef FRAGMENT_SHADER
uniform vec4 uFragColor;
out vec4 FragColor;

void main()
{
    FragColor = (uFragColor == vec4(0.0f, 0.0f, 0.0f, 0.0f)) ? vec4(1.0f, 0.5f, 0.2f, 1.0f) : uFragColor;
}
#endif

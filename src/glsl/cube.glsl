#version 330 core

#ifdef VERTEX_SHADER
layout (location = 0) in vec3 aPos;
uniform vec2 offsetCube;
uniform float sizeCube;

void main()
{
    gl_Position = vec4(
        aPos.x + offsetCube.x,
        aPos.y + offsetCube.y,
        aPos.z,
        sizeCube
    );
}
#endif

#ifdef FRAGMENT_SHADER
out vec4 FragColor;

void main()
{
    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);
}
#endif

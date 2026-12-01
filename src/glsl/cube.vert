#version 330 core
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

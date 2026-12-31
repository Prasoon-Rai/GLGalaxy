#version 410 core

layout(location = 0) in vec3 position;

uniform mat4 view;
uniform mat4 projection;
uniform mat4 model;

void main()
{
    gl_Position = model * projection * view * vec4(position, 1.0);
    gl_PointSize = 1.4f;
}
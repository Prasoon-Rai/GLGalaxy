#version 410 core

layout(location = 0) in vec3 position;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

float hash(float n) {
    return fract(sin(n) * 43758.5453123);
}

void main() {
    float randomValue = hash(float(gl_VertexID));

    gl_Position = projection * view * model * vec4(position, 1.0);
    gl_PointSize = mix(1.0, 3.0, randomValue);
}
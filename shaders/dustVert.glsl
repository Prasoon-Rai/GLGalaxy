#version 410 core

layout(location = 0) in vec3 position;

uniform mat4 view;
uniform mat4 projection;
uniform mat4 model;

uniform float currentTime; // Taking in the current time as input
uniform float dustcloudrotationSpeed;

float hash(float n) {
    return fract(sin(n) * 43758.5453123);
}

void main()
{
    float randomValue = hash(float(gl_VertexID));  // Random value geenerator

    float r = sqrt((position.x * position.x) + (position.z * position.z));

    float angular_v = (-(0.8f / (1.0f + r))) * dustcloudrotationSpeed;
    float theta = angular_v * currentTime;

    float _x = position.x * cos(theta) - position.z * sin(theta);
    float _z = position.x * sin(theta) + position.z * cos(theta);
    float _y = position.y;

    gl_Position = model * projection * view * vec4(_x, _y, _z, 1.0);
    gl_PointSize = mix(1.0, 3.0, randomValue);
}
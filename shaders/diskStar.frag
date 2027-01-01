#version 410 core

out vec4 color;

void main()
{
    vec2 centerOffset = gl_PointCoord - vec2(0.5);
    if (length(centerOffset) > 0.5)
    {
        discard;
    }

    color = vec4(0.982, 0.897, 0.753, 1.0);
}
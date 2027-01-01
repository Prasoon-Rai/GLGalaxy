#version 410 core

out vec4 color;

void main()
{
    vec2 centerOffset = gl_PointCoord - vec2(0.5);
    float d = dot(centerOffset, centerOffset);

    if (length(d) > 0.25)
    {
        discard;
    }

    float k = 20.0f;
    float intensity = exp(-k * d);

    vec3 baseColor = vec3(0.982, 0.897, 0.753);

    color = vec4(baseColor * intensity, 1.0f);
}

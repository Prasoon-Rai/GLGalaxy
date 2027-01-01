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

    float k = 16.0f;
    float intensity = exp(-k * d);
    float opacity = 0.035f;

    vec3 baseColor = vec3(0.55, 0.35, 0.95);
    color = vec4(baseColor * intensity * opacity, 1.0);
}
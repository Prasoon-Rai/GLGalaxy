#version 410 core

out vec4 color;

void main()
{
    vec2 centerOffset = gl_PointCoord - vec2(0.5);
    float d = dot(centerOffset, centerOffset);

    if (length(centerOffset) > 0.5)
    {
        discard;
    }

    float k = 20.0f;
    float intensity = exp(-k * d);

    vec3 baseColor = vec3(0.783, 0.451, 0.184);
    color = vec4(baseColor * intensity, 1.0);
}
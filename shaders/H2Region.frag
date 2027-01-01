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
    float centerBrightness = 3.0f;

    vec3 outerColor = vec3(1.0, 0.25, 0.45);
    vec3 innerColor = vec3(1.0, 1.0, 1.0);
    vec3 baseColor = mix(outerColor, innerColor, pow(intensity, centerBrightness));

    color = vec4(baseColor * intensity, 1.0f);
}
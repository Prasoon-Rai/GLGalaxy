#version 410 core

out vec4 color;

void main()
{
    vec2 centerOffset = gl_PointCoord - vec2(0.5);
    if (length(centerOffset) > 0.5)
    {
        discard;
    }
    
    color = vec4(0.783, 0.451, 0.184, 1.0);
}
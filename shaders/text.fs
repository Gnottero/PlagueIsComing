#version 330 core
in vec2 TexCoords;
out vec4 color;

uniform sampler2D text;
uniform vec3 textColor;
uniform float solid; // if it's more than 0 we draw a plain shape with this opacity (no letter)

// the letter textures only have the red channel, so we use it for the transparency and take the color from textColor
void main()
{    
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r);
    color = solid > 0.0 ? vec4(textColor, solid) : vec4(textColor, 1.0) * sampled;
}

#version 330 core
out vec4 FragColor;

in vec2 TexCoords;

struct Material {
    sampler2D texture_diffuse1;
    vec3 diffuseColor;
};

uniform Material material;
uniform bool hasDiffuseTexture;

void main()
{
    if (hasDiffuseTexture)
        FragColor = texture(material.texture_diffuse1, TexCoords);
    else
        FragColor = vec4(material.diffuseColor, 1.0);
}
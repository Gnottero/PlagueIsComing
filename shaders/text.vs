#version 330 core
layout (location = 0) in vec4 vertex; // xy = position, zw = tex coords
out vec2 TexCoords;

// the positions are already in pixels so an orthographic projection is enough
uniform mat4 projection;

void main()
{
    gl_Position = projection * vec4(vertex.xy, 0.0, 1.0);
    TexCoords = vertex.zw;
}
#ifndef GL_UTILS_H
#define GL_UTILS_H

// helper functions so main.cpp doesn't get huge
//
// NOTE: all the mesh functions here use the same vertex format:
//   x, y, z, u, v  -> 5 floats per vertex (position + texture coords)
//   location 0 = position, location 1 = tex coords (same as in basic.vs)
// everything is drawn with glDrawArrays as triangles, no EBO for now

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <cstddef>

// ----- window -----

// does all the glfw/glad setup stuff and gives back the window
// returns nullptr if something goes wrong (it already prints the error)
// callbacks, mouse capture and glEnable(GL_DEPTH_TEST) you still have to do in main!
GLFWwindow* createWindow(int width, int height, const char* title);

// ----- textures -----

// loads an image with stb_image and makes an opengl texture out of it (with mipmaps)
// works with jpg/png, figures out by itself if it's RGB or RGBA
// wrap: GL_REPEAT if you want it to tile (floor, walls...), GL_CLAMP_TO_EDGE otherwise
// flipY: flips the image because opengl has (0,0) at the bottom, leave it true
// if the file isn't found it prints an error and the texture will just be black
// remember to call glDeleteTextures at the end
unsigned int loadTexture(const char* path, GLint wrap = GL_REPEAT, bool flipY = true);

// ----- meshes -----

// make one with createMesh / createCube / createPlane,
// draw it with drawMesh and free it with deleteMesh
struct Mesh {
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    GLsizei vertexCount = 0; // how many vertices to draw
};

// sends the vertices to the gpu and sets up the VAO + attributes
// sizeBytes is just sizeof(yourArray)
// the data gets copied so you can throw away the array after
Mesh createMesh(const float* vertices, std::size_t sizeBytes);

// basic 1x1x1 cube centered in the origin, every face has the whole texture on it
Mesh createCube();

// flat square on the ground (y = 0), good for the floor
// size: how big the floor is, so 32 means a 32x32 floor
// tileSize: how big one copy of the texture is, 1 = one block like minecraft (for reference)
// e.g. createPlane(32) -> 32x32 floor with the texture repeated once per block
Mesh createPlane(float size, float tileSize = 1.0f);

// vertical 2D quad, good for walls
// height and width define the size of the quad. 
// tileSize: how big one copy of the texture is, 1 = one block like minecraft (for reference)
Mesh createVerticalFlatQuad(float height, float width, float tileSize = 1.0f);

// binds the VAO and draws it
// set the shader, the model matrix and the texture BEFORE calling this
void drawMesh(const Mesh& mesh);

// deletes VAO and VBO, it's fine to call it twice
void deleteMesh(Mesh& mesh);

#endif // GL_UTILS_H

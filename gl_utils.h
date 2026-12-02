#ifndef GL_UTILS_H
#define GL_UTILS_H

// helper functions so main.cpp doesn't get huge
//
// NOTE: all the mesh functions here use the same vertex format:
//   x, y, z, u, v  -> 5 floats per vertex (position + texture coords)
//   location 0 = position, location 1 = tex coords (same as in basic.vs)
// everything is drawn with glDrawElements as triangles: the VBO holds each
// vertex only once and the EBO says which ones make up every triangle
// front faces are counter-clockwise seen from outside (we use back face culling),
// so keep that order if you make a new mesh or it will be invisible

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <cstddef>

// ----- window -----

// does all the glfw/glad setup stuff and gives back the window
// returns nullptr if something goes wrong (it already prints the error)
// callbacks, mouse capture and glEnable (depth test, face culling) you still have to do in main!
GLFWwindow* createWindow(int width, int height, const char* title);

// ----- textures -----

// loads an image with stb_image and makes an opengl texture out of it (with mipmaps)
// works with jpg/png, grayscale or color, with or without alpha (it's always loaded as RGBA)
// wrap: GL_REPEAT if you want it to tile (floor, walls...), GL_CLAMP_TO_EDGE otherwise
// flipY: flips the image because opengl has (0,0) at the bottom, leave it true
// if the file isn't found it prints an error and the texture will just be black
// remember to call glDeleteTextures at the end
unsigned int loadTexture(const char* path, GLint wrap = GL_REPEAT, bool flipY = true);

// ----- meshes -----

// make one with createMesh / createCube / createPlane / createVerticalFlatQuad,
// draw it with drawMesh and free it with deleteMesh
struct Mesh {
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int EBO = 0;
    GLsizei indexCount = 0; // how many indices to draw
};

// sends vertices and indices to the gpu and sets up the VAO + attributes
// vertexBytes / indexBytes are just sizeof(yourArray)
// the data gets copied so you can throw away the arrays after
Mesh createMesh(const float* vertices, std::size_t vertexBytes,
                const unsigned int* indices, std::size_t indexBytes);

// order of the faces inside the cube's EBO, useful with drawMeshRange
enum CubeFace {
    CUBE_BACK,   // -z
    CUBE_FRONT,  // +z
    CUBE_LEFT,   // -x
    CUBE_RIGHT,  // +x
    CUBE_BOTTOM, // -y
    CUBE_TOP     // +y
};

constexpr int INDICES_PER_FACE = 6; // 2 triangles

// basic 1x1x1 cube centered in the origin, every face has the whole texture on it
// 24 vertices and not 8: corners are shared by 3 faces but need different tex coords on each
Mesh createCube();

// flat square on the ground (y = 0), good for the floor
// it only has the upper side, so from below it's not visible
// size: how big the floor is, so 32 means a 32x32 floor
// tileSize: how big one copy of the texture is, 1 = one block like minecraft (for reference)
// e.g. createPlane(32) -> 32x32 floor with the texture repeated once per block
Mesh createPlane(float size, float tileSize = 1.0f);

// vertical 2D quad, good for walls
// height and width define the size of the quad.
// it's only visible from the +z side (turn it with the model matrix to face the right way)
// tileSize: how big one copy of the texture is, 1 = one block like minecraft (for reference)
Mesh createVerticalFlatQuad(float height, float width, float tileSize = 1.0f);

// binds the VAO and draws it
// set the shader, the model matrix and the texture BEFORE calling this
void drawMesh(const Mesh& mesh);

// same but draws only indexCount indices starting from firstIndex
// e.g. only the top of a cube: drawMeshRange(cube, CUBE_TOP * INDICES_PER_FACE, INDICES_PER_FACE)
void drawMeshRange(const Mesh& mesh, GLsizei firstIndex, GLsizei indexCount);

// deletes VAO, VBO and EBO, it's fine to call it twice
void deleteMesh(Mesh& mesh);

#endif // GL_UTILS_H

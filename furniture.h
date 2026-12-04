#ifndef FURNITURE_H
#define FURNITURE_H

#include <cmath>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "gl_utils.h"
#include "shader_s.h"

//textures for a block of books, one for each side of it
struct BookTextures {
    unsigned int spines;     //front face
    unsigned int leftCover;  //left and back faces
    unsigned int rightCover; //right face
    unsigned int pages;      //top and bottom faces
};

//base transform of a piece of furniture: where it stands and how it's turned (degrees around y)
inline glm::mat4 furnitureTransform(glm::vec3 pos, float rotY = 0.0f) {
    glm::mat4 base = glm::translate(glm::mat4(1.0f), pos);
    return glm::rotate(base, glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f));
}

//draws a scaled cube relative to a furniture's base transform
inline void drawBox(const Shader& shader, const Mesh& cube, glm::mat4 base, glm::vec3 pos, glm::vec3 size) {
    base = glm::translate(base, pos);
    base = glm::scale(base, size);
    shader.setMat4("model", base);
    drawMesh(cube);
}

//desk with a letter on it
inline void drawDesk(const Shader& shader, const Mesh& cube, unsigned int woodTex, unsigned int paperTex, glm::vec3 pos, float rotY = 0.0f) {
    glm::mat4 base = furnitureTransform(pos, rotY);

    glBindTexture(GL_TEXTURE_2D, woodTex);
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.80f, 0.0f), glm::vec3(2.0f, 0.1f, 1.0f)); //top
    drawBox(shader, cube, base, glm::vec3(-0.85f, 0.375f, -0.35f), glm::vec3(0.1f, 0.75f, 0.1f)); //legs
    drawBox(shader, cube, base, glm::vec3( 0.85f, 0.375f, -0.35f), glm::vec3(0.1f, 0.75f, 0.1f));
    drawBox(shader, cube, base, glm::vec3(-0.85f, 0.375f,  0.35f), glm::vec3(0.1f, 0.75f, 0.1f));
    drawBox(shader, cube, base, glm::vec3( 0.85f, 0.375f,  0.35f), glm::vec3(0.1f, 0.75f, 0.1f));

    //letter
    glBindTexture(GL_TEXTURE_2D, paperTex);
    glm::mat4 letter = glm::translate(base, glm::vec3(0.2f, 0.865f, 0.05f));
    letter = glm::rotate(letter, glm::radians(15.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    letter = glm::scale(letter, glm::vec3(0.35f, 0.02f, 0.45f));
    shader.setMat4("model", letter);
    drawMesh(cube);
}

//chair
inline void drawChair(const Shader& shader, const Mesh& cube, unsigned int woodTex, glm::vec3 pos, float rotY = 0.0f) {
    glm::mat4 base = furnitureTransform(pos, rotY);

    glBindTexture(GL_TEXTURE_2D, woodTex);
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.43f, 0.0f), glm::vec3(0.55f, 0.06f, 0.55f)); //seat
    drawBox(shader, cube, base, glm::vec3(-0.24f, 0.20f, -0.24f), glm::vec3(0.06f, 0.40f, 0.06f)); //legs
    drawBox(shader, cube, base, glm::vec3( 0.24f, 0.20f, -0.24f), glm::vec3(0.06f, 0.40f, 0.06f));
    drawBox(shader, cube, base, glm::vec3(-0.24f, 0.20f,  0.24f), glm::vec3(0.06f, 0.40f, 0.06f));
    drawBox(shader, cube, base, glm::vec3( 0.24f, 0.20f,  0.24f), glm::vec3(0.06f, 0.40f, 0.06f));
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.73f, -0.245f), glm::vec3(0.55f, 0.54f, 0.06f)); //back
}

//draws one face of a unit cube using a unit quad (createVerticalFlatQuad(1, 1, 1)):
//the quad is moved half a unit along the face normal and turned to face outwards
inline void drawCubeFace(const Shader& shader, const Mesh& quad, const glm::mat4& base, glm::vec3 offset, float angle, glm::vec3 axis) {
    glm::mat4 model = glm::translate(base, offset);
    model = glm::rotate(model, glm::radians(angle), axis);
    shader.setMat4("model", model);
    drawMesh(quad);
}

//book block with diff textures for spines, left/right sides, and top
//it's a box made of 6 quads (like the room), one texture per group of faces
inline void drawBooks(const Shader& shader, const Mesh& quad, glm::mat4 base, glm::vec3 pos, glm::vec3 size, const BookTextures& textures) {
    base = glm::translate(base, pos);
    base = glm::scale(base, size);

    const glm::vec3 X(1.0f, 0.0f, 0.0f), Y(0.0f, 1.0f, 0.0f);

    //book spine (front, +z)
    glBindTexture(GL_TEXTURE_2D, textures.spines);
    drawCubeFace(shader, quad, base, glm::vec3(0.0f, 0.0f, 0.5f), 0.0f, Y);

    //left (-x) and back (-z)
    glBindTexture(GL_TEXTURE_2D, textures.leftCover);
    drawCubeFace(shader, quad, base, glm::vec3(0.0f, 0.0f, -0.5f), 180.0f, Y);
    drawCubeFace(shader, quad, base, glm::vec3(-0.5f, 0.0f, 0.0f), -90.0f, Y);

    //right (+x)
    glBindTexture(GL_TEXTURE_2D, textures.rightCover);
    drawCubeFace(shader, quad, base, glm::vec3(0.5f, 0.0f, 0.0f), 90.0f, Y);

    //top (+y) and bottom (-y)
    glBindTexture(GL_TEXTURE_2D, textures.pages);
    drawCubeFace(shader, quad, base, glm::vec3(0.0f, 0.5f, 0.0f), -90.0f, X);
    drawCubeFace(shader, quad, base, glm::vec3(0.0f, -0.5f, 0.0f), 90.0f, X);
}

//bookshelf with book
inline void drawBookshelf(const Shader& shader, const Mesh& cube, const Mesh& quad, unsigned int woodTex, const BookTextures& books, glm::vec3 pos, float rotY = 0.0f) {
    glm::mat4 base = furnitureTransform(pos, rotY);

    glBindTexture(GL_TEXTURE_2D, woodTex);
    drawBox(shader, cube, base, glm::vec3(-0.87f, 1.2f,  0.0f),  glm::vec3(0.06f, 2.4f, 0.45f));
    drawBox(shader, cube, base, glm::vec3( 0.87f, 1.2f,  0.0f),  glm::vec3(0.06f, 2.4f, 0.45f));
    //back panel: fits between the sides and stops where the shelves start, so no faces overlap (z-fighting)
    drawBox(shader, cube, base, glm::vec3( 0.0f,  1.2f, -0.2025f), glm::vec3(1.68f, 2.4f, 0.045f));

    for (int i = 0; i < 5; i++)
        drawBox(shader, cube, base, glm::vec3(0.0f, 0.03f + i * 0.585f, 0.02f), glm::vec3(1.68f, 0.06f, 0.40f));

    drawBooks(shader, quad, base, glm::vec3(-0.4f, 0.805f, 0.02f), glm::vec3(0.45f, 0.32f, 0.25f), books);
    drawBooks(shader, quad, base, glm::vec3( 0.3f, 0.785f, 0.02f), glm::vec3(0.35f, 0.28f, 0.25f), books);
    drawBooks(shader, quad, base, glm::vec3(-0.1f, 1.38f,  0.02f), glm::vec3(0.55f, 0.30f, 0.25f), books);
}
//stone pedestal
inline void drawPedestal(const Shader& shader, const Mesh& cube, unsigned int stoneTex, glm::vec3 pos) {
    glm::mat4 base = furnitureTransform(pos);

    glBindTexture(GL_TEXTURE_2D, stoneTex);
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.10f,  0.0f), glm::vec3(1.2f, 0.20f, 1.2f));
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.70f,  0.0f), glm::vec3(0.8f, 1.00f, 0.8f));
    drawBox(shader, cube, base, glm::vec3(0.0f, 1.275f, 0.0f), glm::vec3(1.0f, 0.15f, 1.0f));
}

// animated object using translate, rotate and scale over time
inline void drawAnimatedRelic(const Shader& shader, const Mesh& cube, unsigned int tex, glm::vec3 pos, float time) {
    glBindTexture(GL_TEXTURE_2D, tex);
    float bob = sin(time * 2.0f) * 0.15f;
    float scale = 0.4f + 0.05f * sin(time * 3.0f);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, pos + glm::vec3(0.0f, bob, 0.0f));
    model = glm::rotate(model, time, glm::vec3(0.5f, 1.0f, 0.2f));
    model = glm::scale(model, glm::vec3(scale));
    shader.setMat4("model", model);
    drawMesh(cube);
}

#endif
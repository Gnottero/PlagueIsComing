#ifndef FURNITURE_H
#define FURNITURE_H

#include <cmath>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "render/gl_utils.h"
#include "render/model.h"
#include "render/shader_s.h"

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
inline void drawDesk(const Shader& shader, const Mesh& cube, unsigned int woodTex, unsigned int paperTex, glm::vec3 pos, const Material& material, float rotY = 0.0f) {
    glm::mat4 base = furnitureTransform(pos, rotY);

    glBindTexture(GL_TEXTURE_2D, woodTex);
    setActiveMaterial(shader, material);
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
inline void drawChair(const Shader& shader, const Mesh& cube, unsigned int woodTex, glm::vec3 pos, const Material& material, float rotY = 0.0f) {
    glm::mat4 base = furnitureTransform(pos, rotY);

    glBindTexture(GL_TEXTURE_2D, woodTex);
    setActiveMaterial(shader, material);
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.43f, 0.0f), glm::vec3(0.55f, 0.06f, 0.55f)); //seat
    drawBox(shader, cube, base, glm::vec3(-0.24f, 0.20f, -0.24f), glm::vec3(0.06f, 0.40f, 0.06f)); //legs
    drawBox(shader, cube, base, glm::vec3( 0.24f, 0.20f, -0.24f), glm::vec3(0.06f, 0.40f, 0.06f));
    drawBox(shader, cube, base, glm::vec3(-0.24f, 0.20f,  0.24f), glm::vec3(0.06f, 0.40f, 0.06f));
    drawBox(shader, cube, base, glm::vec3( 0.24f, 0.20f,  0.24f), glm::vec3(0.06f, 0.40f, 0.06f));
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.73f, -0.245f), glm::vec3(0.55f, 0.54f, 0.06f)); //back
}

//stone pedestal
inline void drawPedestal(const Shader& shader, const Mesh& cube, unsigned int stoneTex, glm::vec3 pos, const Material& material) {
    glm::mat4 base = furnitureTransform(pos);

    glBindTexture(GL_TEXTURE_2D, stoneTex);
    setActiveMaterial(shader, material);
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.10f,  0.0f), glm::vec3(1.2f, 0.20f, 1.2f));
    drawBox(shader, cube, base, glm::vec3(0.0f, 0.70f,  0.0f), glm::vec3(0.8f, 1.00f, 0.8f));
    drawBox(shader, cube, base, glm::vec3(0.0f, 1.275f, 0.0f), glm::vec3(1.0f, 0.15f, 1.0f));
}

// animated Armillary globe
inline void drawAnimatedRelic(const Shader& shader, const Model& ringOuter, const Model& ringMiddle,
                              const Model& ringInner, const Model& globe, glm::vec3 pos, float time) {
    float scale = 1.6f;

    glm::mat4 base = glm::translate(glm::mat4(1.0f), pos);
    base = glm::scale(base, glm::vec3(scale));

    //outer ring (root)
    glm::mat4 outer = glm::rotate(base, time * 0.45f, glm::vec3(0.0f, 1.0f, 0.0f));
    outer = glm::rotate(outer, glm::radians(15.0f) * sin(time * 0.7f), glm::vec3(0.0f, 0.0f, 1.0f));
    shader.setMat4("model", outer);
    ringOuter.draw(shader);

    //middle ring pivots around outer ring's Y pins
    glm::mat4 middle = glm::rotate(outer, time * 1.1f, glm::vec3(0.0f, 1.0f, 0.0f));
    shader.setMat4("model", middle);
    ringMiddle.draw(shader);

    //inner ring pivots around middle ring's Z pins
    glm::mat4 inner = glm::rotate(middle, time * 1.7f, glm::vec3(0.0f, 0.0f, 1.0f));
    shader.setMat4("model", inner);
    ringInner.draw(shader);

    //globe spins around inner ring's X rod
    glm::mat4 center = glm::rotate(inner, time * 2.5f, glm::vec3(1.0f, 0.0f, 0.0f));
    shader.setMat4("model", center);
    globe.draw(shader);
}

// candle (same position as the light source)
inline void drawCandle(const Shader& shader, const Mesh& cube, unsigned int stoneTex, glm::vec3 pos, const Material& material) {
    glm::mat4 base = furnitureTransform(pos);

    glBindTexture(GL_TEXTURE_2D, stoneTex);
    setActiveMaterial(shader, material);

    drawBox(shader, cube, base, glm::vec3(0.0f, 0.10f,  0.0f), glm::vec3(0.1f, 0.3f, 0.1f));
}

#endif
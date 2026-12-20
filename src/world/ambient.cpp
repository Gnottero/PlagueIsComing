#include "world/ambient.h"

#include <map>
#include <string>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "render/gl_utils.h"

// facing walls have the same size so they can share a mesh, we just move it
static Mesh sideWallMesh, endWallMesh, ceilingMesh, floorMesh;
static unsigned int lWallTexture, rWallTexture, fWallTexture, bWallTexture,
                    ceilingTexture, floorTexture;
static float length, width, height, halfL, halfW, halfH;
static bool text_set = false;

void createRoom(float room_length, float room_width, float room_height)
{
  deleteRoom();
  length = room_length;
  width = room_width;
  height = room_height;

  halfL = length / 2.0f;
  halfW = width  / 2.0f;
  halfH = height / 2.0f;

  sideWallMesh = createVerticalFlatQuad(height, length, 4.0f); // left and right
  endWallMesh = createVerticalFlatQuad(height, width, 4.0f);   // front and back
  ceilingMesh = createVerticalFlatQuad(length, width, 6.0f);
  floorMesh = createVerticalFlatQuad(length, width, 10.0f);
}
Material stoneMaterial = createMaterial(
    glm::vec3(0.3f),
    glm::vec3(0.8f),    
    glm::vec3(0.05f),   
    8.0f);        
    Material woodMaterial = createMaterial(
    glm::vec3(0.3f),
    glm::vec3(0.8f),
    glm::vec3(0.05f),  
    8.0f);
void setRoomTextures(const char *leftTex, const char *rightTex, const char *frontTex,
                     const char *backTex, const char *ceilingTex, const char *floorTex)
{
  // the 4 walls usually have the same image,
  // so load it once and reuse the id
  std::map<std::string, unsigned int> loaded;
  auto load = [&loaded](const char *path) {
    unsigned int &id = loaded[path]; // 0 if this path isn't loaded yet
    if (!id)
      id = loadTexture(path);
    return id;
  };

  lWallTexture = load(leftTex);
  rWallTexture = load(rightTex);
  fWallTexture = load(frontTex);
  bWallTexture = load(backTex);
  ceilingTexture = load(ceilingTex);
  floorTexture = load(floorTex);
  text_set =  lWallTexture && rWallTexture && fWallTexture &&
              bWallTexture && ceilingTexture && floorTexture;
}

void drawRoom(Shader &ourShader)
{
  if (!text_set) // no textures, don't draw
    return;

  // for each wall bind the texture, move/rotate the quad and draw
  glm::mat4 model;

  glBindTexture(GL_TEXTURE_2D, fWallTexture);

  model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, halfH, -halfL));
  ourShader.setMat4("model", model);
  drawMesh(endWallMesh);


  setActiveMaterial(ourShader, stoneMaterial);
  glBindTexture(GL_TEXTURE_2D, bWallTexture);
  model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, halfH, halfL));
  model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  ourShader.setMat4("model", model);
  drawMesh(endWallMesh);

  glBindTexture(GL_TEXTURE_2D, rWallTexture);
  model = glm::translate(glm::mat4(1.0f), glm::vec3(halfW, halfH, 0.0f));
  model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  ourShader.setMat4("model", model);
  drawMesh(sideWallMesh);

  glBindTexture(GL_TEXTURE_2D, lWallTexture);
  model = glm::translate(glm::mat4(1.0f), glm::vec3(-halfW, halfH, 0.0f));
  model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  ourShader.setMat4("model", model);
  drawMesh(sideWallMesh);

  glBindTexture(GL_TEXTURE_2D, ceilingTexture);
  model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, height, 0.0f));
  model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
  ourShader.setMat4("model", model);
  drawMesh(ceilingMesh);

  glBindTexture(GL_TEXTURE_2D, floorTexture);
  model = glm::rotate(glm::mat4(1.0f), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
  ourShader.setMat4("model", model);
  drawMesh(floorMesh);
}


void deleteRoom(){
  deleteMesh(sideWallMesh);
  deleteMesh(endWallMesh);
  deleteMesh(ceilingMesh);
  deleteMesh(floorMesh);
  // some ids are repeated, deleting them twice is ok
  glDeleteTextures(1, &lWallTexture);
  glDeleteTextures(1, &rWallTexture);
  glDeleteTextures(1, &fWallTexture);
  glDeleteTextures(1, &bWallTexture);
  glDeleteTextures(1, &ceilingTexture);
  glDeleteTextures(1, &floorTexture);
  lWallTexture = rWallTexture = fWallTexture = bWallTexture = ceilingTexture = floorTexture = 0;
  text_set = false;
}
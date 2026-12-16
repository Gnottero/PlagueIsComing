#include "ambient.h"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "gl_utils.h"

static Mesh lWallMesh, rWallMesh, fWallMesh, bWallMesh, ceilingMesh, floorMesh;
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

  lWallMesh = createVerticalFlatQuad(height, length, 4.0f);
  rWallMesh = createVerticalFlatQuad(height, length, 4.0f);
  fWallMesh = createVerticalFlatQuad(height, width, 4.0f);
  bWallMesh = createVerticalFlatQuad(height, width, 4.0f);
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
  lWallTexture = loadTexture(leftTex);
  rWallTexture = loadTexture(rightTex);
  fWallTexture = loadTexture(frontTex);
  bWallTexture = loadTexture(backTex);
  ceilingTexture = loadTexture(ceilingTex);
  floorTexture = loadTexture(floorTex);
  text_set =  lWallTexture && rWallTexture && fWallTexture &&
              bWallTexture && ceilingTexture && floorTexture;
}

void drawRoom(Shader &ourShader)
{
  if (!text_set)
    return;

  
  glm::mat4 model;

  glBindTexture(GL_TEXTURE_2D, fWallTexture);

  model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, halfH, -halfL));
  ourShader.setMat4("model", model);


  drawMesh(fWallMesh);
  setActiveMaterial(ourShader, stoneMaterial);
  glBindTexture(GL_TEXTURE_2D, bWallTexture);
  model = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, halfH, halfL));
  model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  ourShader.setMat4("model", model);
  drawMesh(bWallMesh);

  glBindTexture(GL_TEXTURE_2D, rWallTexture);
  model = glm::translate(glm::mat4(1.0f), glm::vec3(halfW, halfH, 0.0f));
  model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  ourShader.setMat4("model", model);
  drawMesh(rWallMesh);

  glBindTexture(GL_TEXTURE_2D, lWallTexture);
  model = glm::translate(glm::mat4(1.0f), glm::vec3(-halfW, halfH, 0.0f));
  model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
  ourShader.setMat4("model", model);
  drawMesh(lWallMesh);
  setActiveMaterial(ourShader, woodMaterial);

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
  deleteMesh(lWallMesh);
  deleteMesh(rWallMesh);
  deleteMesh(fWallMesh);
  deleteMesh(bWallMesh);
  deleteMesh(ceilingMesh);
  deleteMesh(floorMesh);
  glDeleteTextures(1, &lWallTexture);
  glDeleteTextures(1, &rWallTexture);
  glDeleteTextures(1, &fWallTexture);
  glDeleteTextures(1, &bWallTexture);
  glDeleteTextures(1, &ceilingTexture);
  glDeleteTextures(1, &floorTexture);
  lWallTexture = rWallTexture = fWallTexture = bWallTexture = ceilingTexture = floorTexture = 0;
  text_set = false;
}
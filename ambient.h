#ifndef AMBIENT_H
#define AMBIENT_H


#include "shader_s.h"

void createRoom(float room_length, float room_width, float room_height);
void drawRoom(Shader &ourShader);
void setRoomTextures(const char *leftTexture, const char *rightTexture, const char *frontTexture,
                     const char *backTexture, const char *ceilingTexture,
                     const char *floorTexture);
void deleteRoom();

#endif
#ifndef AMBIENT_H
#define AMBIENT_H


#include "render/shader_s.h"

// makes a room of the given size, centered on (0,0,0)
// made of 6 quads: 4 walls, ceiling and floor
// call setRoomTextures() after this or nothing gets drawn
void createRoom(float room_length, float room_width, float room_height);

// draws the room, does nothing if there are no textures
void drawRoom(Shader &ourShader);

// gives a texture to each side, call it after createRoom
// order: left, right, front, back, ceiling, floor
void setRoomTextures(const char *leftTexture, const char *rightTexture, const char *frontTexture,
                     const char *backTexture, const char *ceilingTexture,
                     const char *floorTexture);

// frees the meshes and textures
void deleteRoom();

#endif
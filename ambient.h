#ifndef AMBIENT_H
#define AMBIENT_H


#include "shader_s.h"

// creates a room with the specified size. It will be centered in (0,0,0)
// it's not a single mesh but 6 quads (4 walls, ceiling, floor)
// setRoomTextures() needs to be called after creating the room otherwise it will not be drawn
void createRoom(float room_length, float room_width, float room_height);

// draws the room with previously specified textures
// if no textures were set the function will return without drowing anything
void drawRoom(Shader &ourShader);

// needs to be called after creating the room
// it will set the textures for the 6 walls
// in order: left wall, righ wall, front wall, back wall, ceiling, floor
void setRoomTextures(const char *leftTexture, const char *rightTexture, const char *frontTexture,
                     const char *backTexture, const char *ceilingTexture,
                     const char *floorTexture);

// deletes the meshes and textures of the room
void deleteRoom();

#endif
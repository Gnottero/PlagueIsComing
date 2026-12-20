#ifndef INTERACTABLE_H
#define INTERACTABLE_H

#include <algorithm>
#include <string>
#include <utility>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "game/dialogue.h"

//something the player can look at and use. to make a new object you extend this class and write interact()
//(there are some in objects.h). to know if you're looking at it we use an invisible box,
//so draw the object like always and put the box around it
class Interactable {
public:
    std::string name;    //name of the object, e.g. "Letter"
    std::string action;  //what the button does, e.g. "Read"
    glm::vec3 position;  //center of the box, the marker is drawn here
    glm::mat4 toLocal;   //goes from world coordinates to the box's coordinates
    glm::vec3 halfSize;  //half the size of the box
    bool enabled = true; //put false if you can't interact with it anymore

    Interactable(std::string name, std::string action, glm::vec3 pos, float rotY, glm::vec3 halfSize)
        : name(std::move(name)), action(std::move(action)), position(pos),
          toLocal(glm::inverse(glm::rotate(glm::translate(glm::mat4(1.0f), pos), glm::radians(rotY), glm::vec3(0.0f, 1.0f, 0.0f)))),
          halfSize(halfSize) {}
    virtual ~Interactable() = default;

    //called when you press the button. use dialogue to say something or open a letter
    virtual void interact(Dialogue& dialogue) = 0;
};

//how far along the ray we hit the box, negative if we miss it
//dir has to be normalized
inline float rayBoxDistance(glm::vec3 origin, glm::vec3 dir, const glm::mat4& toLocal, glm::vec3 halfSize) {
    //we move the ray into the box's coordinates, there the box is straight and centered in the origin
    glm::vec3 o = glm::vec3(toLocal * glm::vec4(origin, 1.0f));
    glm::vec3 d = glm::vec3(toLocal * glm::vec4(dir, 0.0f));

    //slab method: check the ray against the 3 pairs of faces
    float tNear = 0.0f, tFar = 1e30f;
    for (int i = 0; i < 3; i++) {
        if (d[i] == 0.0f) {
            if (o[i] < -halfSize[i] || o[i] > halfSize[i]) return -1.0f;
            continue;
        }
        float t1 = (-halfSize[i] - o[i]) / d[i];
        float t2 = ( halfSize[i] - o[i]) / d[i];
        if (t1 > t2) std::swap(t1, t2);
        tNear = std::max(tNear, t1);
        tFar  = std::min(tFar, t2);
        if (tNear > tFar) return -1.0f;
    }
    return tNear;
}

//returns the closest object you're looking at, or nullptr if there's nothing close enough
//walls and desks don't block the view, only other interactables do
inline Interactable* findLookedAt(const std::vector<Interactable*>& objects, glm::vec3 origin, glm::vec3 dir, float reach) {
    Interactable* closest = nullptr;
    for (Interactable* object : objects) {
        if (!object->enabled) continue;
        float distance = rayBoxDistance(origin, dir, object->toLocal, object->halfSize);
        if (distance >= 0.0f && distance <= reach) {
            reach = distance;
            closest = object;
        }
    }
    return closest;
}

#endif

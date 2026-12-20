#ifndef OBJECTS_H
#define OBJECTS_H

#include "game/interactable.h"

//all the objects you can interact with. to add one, extend Interactable, pass name, action and
//box size to the constructor and write interact()

class Letter : public Interactable {
public:
    Letter(glm::vec3 pos, float rotY = 0.0f)
        : Interactable("Letter", "Read", pos, rotY, glm::vec3(0.18f, 0.03f, 0.23f)) {}

    void interact(Dialogue& dialogue) override {
        dialogue.openLetter("king_letter", "The plague is coming... I don't like the sound of this.", "letter_remark");
    }
};

class Bookshelf : public Interactable {
public:
    Bookshelf(glm::vec3 pos, float rotY = 0.0f)
        : Interactable("Bookshelf", "Search", pos, rotY, glm::vec3(0.9f, 0.97f, 0.23f)) {}

    void interact(Dialogue& dialogue) override {
        dialogue.say("Nothing but dusty old books.", "bookshelf");
    }
};

class Relic : public Interactable {
public:
    float time = 0.0f; //animation time, stays the same while the relic is stopped

    Relic(glm::vec3 pos)
        : Interactable("Relic", "Stop", pos, 0.0f, glm::vec3(0.35f, 0.45f, 0.35f)) {}

    //call this every frame
    void update(float deltaTime) {
        if (spinning)
            time += deltaTime;
    }

    void interact(Dialogue&) override {
        spinning = !spinning;
        action = spinning ? "Stop" : "Awaken";
    }

private:
    bool spinning = true;
};

#endif

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <string>
#include <vector>

#include "render/gl_utils.h"
#include "player/camera.h"
#include "game/dialogue.h"
#include "game/objects.h"
#include "ui/hud.h"
#include "world/scene.h"
#include "render/lighting.h"
void framebufferSizeCallback(GLFWwindow* window, int width, int height);
void mouseCallback(GLFWwindow* window, double xpos, double ypos);
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window, Dialogue& dialogue, Interactable* lookedAt, bool& lookOutdated);

// window size, changes if you resize it
unsigned int scrWidth = 800;
unsigned int scrHeight = 600;

// camera
Camera camera;
float lastX = scrWidth / 2.0f;
float lastY = scrHeight / 2.0f;
bool firstMouse = true;
bool mouseLocked = false; // true while reading a letter so the camera doesn't turn

// interaction
const int INTERACT_KEY = GLFW_KEY_E;
const char* INTERACT_KEY_NAME = "E";
const float INTERACT_REACH = 2.5f; // max distance to use something

// calls glfwTerminate when main ends. we declare it first so it gets destroyed last,
// because the other objects still need opengl when they clean up
struct GlfwGuard {
    ~GlfwGuard() { glfwTerminate(); }
};

int main() {
    // window + opengl
    GLFWwindow* window = createWindow(scrWidth, scrHeight, "Plague Is Coming");
    if (!window)
        return -1;
    GlfwGuard glfw;
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetScrollCallback(window, scrollCallback);

    // hide the mouse and keep it inside the window
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // so near things cover the far ones
    glEnable(GL_DEPTH_TEST);
    // don't draw the faces we're looking at from behind
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    Scene scene;
    Hud hud;
    Dialogue dialogue;

    // interactable objects
    // what each one does is in objects.h, here we only place them
    Letter letter(glm::vec3(0.2f, 0.88f, -2.15f), 15.0f);
    Bookshelf bookshelf(glm::vec3(3.7f, 0.97f, -2.2f), -90.0f);
    Relic relic(glm::vec3(0.0f, 2.0f, -5.2f));
    std::vector<Interactable*> interactables = { &letter, &bookshelf, &relic };
    Interactable* lookedAt = nullptr; // the object we're looking at
    bool lookOutdated = true;         // set to true to check again even if the camera is still
    // where the camera was at the last check
    glm::vec3 lastPosition(0.0f), lastFront(0.0f);

    float lastFrame = 0.0f;

    // game loop
    while (!glfwWindowShouldClose(window)) {
        // time of the last frame, so the speed doesn't change with the fps
        float currentFrame = static_cast<float>(glfwGetTime());
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, dialogue, lookedAt, lookOutdated);
        mouseLocked = !dialogue.letter().empty();
        camera.update(deltaTime);
        // only check again if the camera moved or turned (or we used something)
        if (lookOutdated || camera.front != lastFront || camera.position != lastPosition) {
            lookedAt = findLookedAt(interactables, camera.position, camera.front, INTERACT_REACH);
            lastFront = camera.front;
            lastPosition = camera.position;
            lookOutdated = false;
        }
        relic.update(deltaTime);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        // zoom and window size can change so we redo the projection every frame
        glm::mat4 projection = glm::perspective(glm::radians(camera.zoom), (float)scrWidth / (float)scrHeight, 0.1f, 100.0f);
        glm::mat4 view = camera.getViewMatrix();
        scene.draw(projection, view, camera.position, relic.time);
        hud.draw(scene, dialogue, interactables, lookedAt, projection * view, camera.position, INTERACT_KEY_NAME, scrWidth, scrHeight);

        // show the frame and read keyboard/mouse
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    return 0;
}

// reads the keys every frame
void processInput(GLFWwindow* window, Dialogue& dialogue, Interactable* lookedAt, bool& lookOutdated) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    static bool interactHeld = false; // so holding the key only counts once
    bool interactPressed = glfwGetKey(window, INTERACT_KEY) == GLFW_PRESS;
    bool interactNow = interactPressed && !interactHeld; // true only in the first frame the key is down
    interactHeld = interactPressed;

    // if a letter is open the only thing you can do is close it
    if (!dialogue.letter().empty()) {
        if (interactNow)
            dialogue.closeLetter();
        return;
    }

    static const struct { int key; Camera_Movement move; } controls[] = {
        { GLFW_KEY_W, FORWARD }, { GLFW_KEY_S, BACKWARD }, { GLFW_KEY_A, LEFT }, { GLFW_KEY_D, RIGHT },
        { GLFW_KEY_SPACE, JUMP }, { GLFW_KEY_LEFT_SHIFT, CROUCH }, { GLFW_KEY_LEFT_CONTROL, SPRINT }
    };
    for (const auto& control : controls)
        if (glfwGetKey(window, control.key) == GLFW_PRESS)
            camera.processMovement(control.move);

    if (interactNow && lookedAt) {
        lookedAt->interact(dialogue);
        if (!lookedAt->enabled)
            lookOutdated = true; // it turned itself off, so remove the prompt
    }
}

// called by glfw when the window is resized
void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    // use the whole window (on retina screens this is bigger than the window size)
    // when minimized it's 0x0, skip it or we divide by zero in the aspect ratio
    glViewport(0, 0, width, height);
    if (width > 0 && height > 0) {
        scrWidth = width;
        scrHeight = height;
    }
}


// called by glfw when the mouse moves
void mouseCallback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    // first time we don't have an old position, without this the camera jumps
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    if (!mouseLocked)
        camera.processMouse(xoffset, yoffset);
}

// called by glfw on scroll wheel
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.processMouseScroll(static_cast<float>(yoffset));
}
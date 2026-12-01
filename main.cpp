#include <cmath>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "gl_utils.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "shader_s.h"
#include "camera.h"
#include "furniture.h"
#include "ambient.h"

void framebufferSizeCallback(GLFWwindow* window, int width, int height);
void mouseCallback(GLFWwindow* window, double xpos, double ypos);
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

// settings
unsigned int scrWidth = 800;
unsigned int scrHeight = 600;

// camera
Camera camera;
float lastX = scrWidth / 2.0f;
float lastY = scrHeight / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f; // time between current frame and last frame
float lastFrame = 0.0f;

int main() {
    // window + OpenGL context
    // -----------------------
    GLFWwindow* window = createWindow(scrWidth, scrHeight, "Plague Is Coming");
    if (!window)
        return -1;
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetScrollCallback(window, scrollCallback);

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // configure global opengl state
    // -----------------------------
    glEnable(GL_DEPTH_TEST);

    // build and compile our shader program
    // ------------------------------------
    Shader ourShader("shaders/basic.vs", "shaders/basic.fs");

    // meshes
    // ------
    Mesh cube = createCube();
    Mesh floor = createPlane(32, 1);

    // creates room with custom size and then specifies the textures for the walls
    createRoom(12.0f, 8.0f, 4.0f);
    setRoomTextures("resources/rock_wall.jpg", "resources/rock_wall.jpg", "resources/rock_wall.jpg", "resources/rock_wall.jpg", "resources/wood2.jpg", "resources/worn_wood.jpg");

    // textures
    // --------
    unsigned int cubeTexture = loadTexture("resources/blackstone.png");
    unsigned int floorTexture = loadTexture("resources/acacia_log_top.png");
    unsigned int woodTexture  = loadTexture("resources/wood.png");
    unsigned int paperTexture = loadTexture("resources/paper.jpg");
    unsigned int bookTexture  = loadTexture("resources/books.jpg");
    unsigned int relicTexture = loadTexture("resources/relic.jpg");
    unsigned int bookLeftTexture  = loadTexture("resources/bookside1.jpg");
    unsigned int bookRightTexture = loadTexture("resources/bookside2.jpg");
    unsigned int bookTopTexture   = loadTexture("resources/bookspine.jpg");

    // tell opengl for each sampler to which texture unit it belongs to (only has to be done once)
    // -------------------------------------------------------------------------------------------
    ourShader.use();
    ourShader.setInt("texture1", 0);

    //static float angle = 0.0f;

    // render loop
    // -----------
    while (!glfwWindowShouldClose(window)) {
        // per-frame time logic
        // --------------------
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        // input
        // -----
        processInput(window);
        camera.update(deltaTime);

        // render
        // ------
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                
        // activate shader
        ourShader.use();
        
        // pass projection matrix to shader (note that in this case it could change every frame)
        glm::mat4 projection = glm::perspective(glm::radians(camera.zoom), (float)scrWidth / (float)scrHeight, 0.1f, 100.0f);
        ourShader.setMat4("projection", projection);
        
        // camera/view transformation
        glm::mat4 view = camera.getViewMatrix();
        ourShader.setMat4("view", view);
        // glm::mat4 model = glm::mat4(1.0f);
        
        // // bind textures on corresponding texture units
        // glActiveTexture(GL_TEXTURE0);
        
        // // floor texture
        // glBindTexture(GL_TEXTURE_2D, floorTexture);
        // ourShader.setMat4("model", model);
        // drawMesh(floor);
        
        
        // // cube texture
        // glBindTexture(GL_TEXTURE_2D, cubeTexture);
        // model = glm::translate(model, glm::vec3(0.0f, 2.5f, 0.0f));
        // angle += 10 * deltaTime;
        // model = glm::rotate(model, glm::radians(10.0f), glm::vec3(cos(angle), 1.0f, sin(angle)));
        // ourShader.setMat4("model", model);
        // drawMesh(cube);
        
        
        //furniture placeholders
        drawDesk(ourShader, cube, woodTexture, paperTexture, glm::vec3(0.0f, 0.0f, -2.2f));
        drawChair(ourShader, cube, woodTexture, glm::vec3(0.0f, 0.0f, -2.75f));
        drawBookshelf(ourShader, cube, woodTexture, bookTexture, bookLeftTexture, bookRightTexture, bookTopTexture, glm::vec3(3.7f, 0.0f, -2.2f), -90.0f);
        
        //animated object and pedestal
        drawPedestal(ourShader, cube, cubeTexture, glm::vec3(0.0f, 0.0f, -5.2f));
        drawAnimatedRelic(ourShader, cube, relicTexture, glm::vec3(0.0f, 2.0f, -5.2f), currentFrame);

        // draws the 6 walls
        drawRoom(ourShader);
        
        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    deleteMesh(cube);
    deleteMesh(floor);
    glDeleteTextures(1, &floorTexture);
    glDeleteTextures(1, &cubeTexture);
    glDeleteTextures(1, &floorTexture);
    glDeleteTextures(1, &woodTexture);
    glDeleteTextures(1, &paperTexture);
    glDeleteTextures(1, &bookTexture);
    glDeleteTextures(1, &relicTexture);
    glDeleteTextures(1, &bookLeftTexture);
    glDeleteTextures(1, &bookRightTexture);
    glDeleteTextures(1, &bookTopTexture);
    deleteRoom();
    // glfw: terminate, clearing all previously allocated GLFW resources.
    // ------------------------------------------------------------------
    glfwTerminate();
    return 0;
}

// process all input: query GLFW whether relevant keys are pressed/released this frame and react accordingly
// ---------------------------------------------------------------------------------------------------------
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.processMovement(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.processMovement(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.processMovement(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.processMovement(RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.processMovement(JUMP, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        camera.processMovement(CROUCH, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        camera.processMovement(SPRINT, deltaTime);
}

// glfw: whenever the window size changed (by OS or user resize) this callback function executes
// ---------------------------------------------------------------------------------------------
void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
    if (width > 0 && height > 0) {
        scrWidth = width;
        scrHeight = height;
    }
}


// glfw: whenever the mouse moves, this callback is called
// -------------------------------------------------------
void mouseCallback(GLFWwindow* window, double xposIn, double yposIn) {
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top

    lastX = xpos;
    lastY = ypos;

    camera.processMouse(xoffset, yoffset);
}

// glfw: whenever the mouse scroll wheel scrolls, this callback is called
// ----------------------------------------------------------------------
void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    camera.processMouseScroll(static_cast<float>(yoffset));
}
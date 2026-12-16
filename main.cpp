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
    // don't draw the faces we're looking at from behind
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    // build and compile our shader program
    // ------------------------------------
    Shader ourShader("shaders/basic.vs", "shaders/basic.fs");

    // meshes
    // ------
    Mesh cube = createCube();
    Mesh unitQuad = createVerticalFlatQuad(1.0f, 1.0f, 1.0f); // 1x1 quad with the whole texture, used to build the books

    // creates room with custom size and then specifies the textures for the walls
    createRoom(12.0f, 8.0f, 4.0f);
    setRoomTextures("resources/rock_wall.jpg", "resources/rock_wall.jpg", "resources/rock_wall.jpg", "resources/rock_wall.jpg", "resources/wood2.jpg", "resources/worn_wood.jpg");

    // textures
    // --------
    unsigned int cubeTexture = loadTexture("resources/blackstone.png");
    unsigned int woodTexture  = loadTexture("resources/wood.png");
    unsigned int paperTexture = loadTexture("resources/paper.jpg");
    unsigned int relicTexture = loadTexture("resources/relic.jpg");

    BookTextures bookTextures;
    bookTextures.spines     = loadTexture("resources/books.jpg");
    bookTextures.leftCover  = loadTexture("resources/bookside1.jpg");
    bookTextures.rightCover = loadTexture("resources/bookside2.jpg");
    bookTextures.pages      = loadTexture("resources/bookspine.jpg");

    // tell opengl for each sampler to which texture unit it belongs to (only has to be done once)
    // -------------------------------------------------------------------------------------------
    ourShader.use();
    ourShader.setInt("texture1", 0);
    ourShader.setVec3("light.position", glm::vec3(-0.5f, 1.0f, -2.2f));
    ourShader.setVec3("light.ambient", glm::vec3(1.0f, 0.58f, 0.16f) * 0.15f);
    ourShader.setVec3("light.diffuse", glm::vec3(1.0f, 0.58f, 0.16f));
    ourShader.setVec3("light.specular", glm::vec3(1.0f, 0.58f, 0.16f) * 0.5f);
    ourShader.setFloat("light.constant", 1.0f);
    ourShader.setFloat("light.linear", 0.24f);
    ourShader.setFloat("light.constant", 0.1f);

    Material obsidianMaterial = createMaterial(glm::vec3(0.05375, 0.05, 0.06625), glm::vec3(0.18275, 0.17, 0.22525), glm::vec3(1.0), 0.3 * 128);
    Material emeraldMaterial = createMaterial(glm::vec3(0.0215, 0.1745, 0.0215), glm::vec3(0.07568, 0.61424, 0.07568), glm::vec3(0.633, 0.727811, 0.633), 0.6 * 128);
    Material defaultMat = createMaterial(glm::vec3(1.0f), glm::vec3(1.0f), glm::vec3(0.0f), 32.0f);
    Material woodMaterial = createMaterial(glm::vec3(0.3f), glm::vec3(0.8f), glm::vec3(0.05f), 8.0f);
    // render loop
    // -----------
    while (!glfwWindowShouldClose(window)) {
        ourShader.setVec3("viewPos", camera.position);
        setActiveMaterial(ourShader, defaultMat);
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

        // the textures of everything we draw go on texture unit 0
        glActiveTexture(GL_TEXTURE0);

        //furniture placeholders
        setActiveMaterial(ourShader, woodMaterial);
        drawBookshelf(ourShader, cube, unitQuad, woodTexture, bookTextures, glm::vec3(3.7f, 0.0f, -2.2f), -90.0f);
        drawDesk(ourShader, cube, woodTexture, paperTexture, glm::vec3(0.0f, 0.0f, -2.2f));
        drawChair(ourShader, cube, woodTexture, glm::vec3(0.0f, 0.0f, -2.75f));
        
        //animated object and pedestal
        drawRoom(ourShader);
        setActiveMaterial(ourShader, obsidianMaterial);

        drawPedestal(ourShader, cube, cubeTexture, glm::vec3(0.0f, 0.0f, -5.2f));
        setActiveMaterial(ourShader, emeraldMaterial);
        drawAnimatedRelic(ourShader, cube, relicTexture, glm::vec3(0.0f, 2.0f, -5.2f), currentFrame);

        // draws the 6 walls
        
        // glfw: swap buffers and poll IO events (keys pressed/released, mouse moved etc.)
        // -------------------------------------------------------------------------------
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // optional: de-allocate all resources once they've outlived their purpose:
    // ------------------------------------------------------------------------
    deleteMesh(cube);
    deleteMesh(unitQuad);
    glDeleteTextures(1, &cubeTexture);
    glDeleteTextures(1, &woodTexture);
    glDeleteTextures(1, &paperTexture);
    glDeleteTextures(1, &relicTexture);
    glDeleteTextures(1, &bookTextures.spines);
    glDeleteTextures(1, &bookTextures.leftCover);
    glDeleteTextures(1, &bookTextures.rightCover);
    glDeleteTextures(1, &bookTextures.pages);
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
        camera.processMovement(FORWARD);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.processMovement(BACKWARD);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.processMovement(LEFT);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.processMovement(RIGHT);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        camera.processMovement(JUMP);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        camera.processMovement(CROUCH);
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
        camera.processMovement(SPRINT);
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
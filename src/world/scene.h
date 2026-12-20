#ifndef SCENE_H
#define SCENE_H

#include <glm/glm.hpp>

#include "render/gl_utils.h"
#include "render/model.h"
#include "render/shader_s.h"
#include "world/ambient.h"
#include "world/furniture.h"

//all the 3d stuff of the room, loaded once and freed at the end
//it needs opengl, so create it after the window and destroy it before glfwTerminate
class Scene {
public:
    Shader shader{"shaders/basic.vs", "shaders/basic.fs"};
    Mesh cube = createCube();
    Mesh quad = createVerticalFlatQuad(1.0f, 1.0f, 1.0f); //1x1, used by the letter screen
    unsigned int paperTexture = loadTexture("resources/paper.jpg");

    Scene() {
        createRoom(12.0f, 8.0f, 4.0f);
        const char* wall = "resources/rock_wall.jpg";
        setRoomTextures(wall, wall, wall, wall, "resources/wood2.jpg", "resources/worn_wood.jpg");
        shader.use();
        shader.setInt("texture1", 0);
        Light candle;
        glm::vec3 candleColor = glm::vec3(1.0f, 0.58f, 0.16f);

        candle.position = glm::vec3(-0.5f, 1.3f, -2.2f);
        candle.ambient = candleColor * 0.15f;
        candle.diffuse = candleColor;
        candle.specular = candleColor * 0.5f;
        candle.constant = 0.7;
        candle.linear = 0.1f;
        candle.quadratic = 0.05f;
        setActiveLight(shader, candle);
    }

    ~Scene() {
        deleteMesh(cube);
        deleteMesh(quad);
        const unsigned int textures[] = { paperTexture, stoneTexture, woodTexture, relicTexture };
        glDeleteTextures(4, textures);
        deleteRoom();
    }

    Scene(const Scene&) = delete;
    Scene& operator=(const Scene&) = delete;

    void draw(const glm::mat4& projection, const glm::mat4& view, float relicTime) {
        shader.use();
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        glActiveTexture(GL_TEXTURE0);

        drawDesk(shader, cube, woodTexture, paperTexture, glm::vec3(0.0f, 0.0f, -2.2f));
        drawChair(shader, cube, woodTexture, glm::vec3(0.0f, 0.0f, -2.75f));
        drawPedestal(shader, cube, stoneTexture, glm::vec3(0.0f, 0.0f, -5.2f));
        drawAnimatedRelic(shader, cube, relicTexture, glm::vec3(0.0f, 2.0f, -5.2f), relicTime);
        drawRoom(shader);

        //the blender models use another shader
        modelShader.use();
        modelShader.setMat4("projection", projection);
        modelShader.setMat4("view", view);
        modelShader.setMat4("model", furnitureTransform(glm::vec3(3.7f, 0.0f, -2.2f), -90.0f));
        bookshelf.draw(modelShader);
    }

private:
    Shader modelShader{"shaders/model.vs", "shaders/model.fs"};
    Model bookshelf{"resources/Bookshelf/bookshelf.obj"};
    unsigned int stoneTexture = loadTexture("resources/blackstone.png");
    unsigned int woodTexture = loadTexture("resources/wood.png");
    unsigned int relicTexture = loadTexture("resources/relic.jpg");
};

#endif

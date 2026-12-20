#ifndef TEXT_H
#define TEXT_H

#include <array>
#include <string>
#include <glm/glm.hpp>

#include "render/shader_s.h"

//writes text on the screen using a .ttf font, one texture per ascii character
//x and y are pixels from the bottom left, y is the line the letters sit on
class TextRenderer {
public:
    //if the font doesn't load it prints an error and draws nothing
    TextRenderer(const char* fontPath, unsigned int pixelSize);
    ~TextRenderer();
    TextRenderer(const TextRenderer&) = delete;
    TextRenderer& operator=(const TextRenderer&) = delete;

    //call it when the window size could have changed
    void setScreen(unsigned int width, unsigned int height);
    void draw(const std::string& text, float x, float y, float scale, glm::vec3 color = glm::vec3(1.0f)) const;
    void drawCentered(const std::string& text, float y, float scale, glm::vec3 color = glm::vec3(1.0f)) const;
    //diamond centered in (x, y), radius goes from the center to a corner
    void drawDiamond(float x, float y, float radius, glm::vec3 color, float alpha = 1.0f) const;
    //width in pixels of a line of text
    float width(const std::string& text, float scale) const;

private:
    struct Character {
        unsigned int texture;  //0 if it didn't load
        glm::ivec2 size;       //width and height in pixels
        glm::ivec2 bearing;    //offset from the baseline
        unsigned int advance;  //space to the next letter, in 1/64 of a pixel
    };

    Shader shader{"shaders/text.vs", "shaders/text.fs"};
    std::array<Character, 128> characters{};
    unsigned int VAO = 0, VBO = 0;
    float screenWidth = 0.0f;

    //nullptr if we don't have the character (like accented letters)
    const Character* find(char c) const;
};

#endif

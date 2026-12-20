#include "ui/text.h"

#include <iostream>

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H
#include FT_OUTLINE_H

TextRenderer::TextRenderer(const char* fontPath, unsigned int pixelSize) {
    FT_Library ft;
    if (FT_Init_FreeType(&ft)) {
        std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
        return;
    }
    FT_Face face;
    if (FT_New_Face(ft, fontPath, 0, &face)) {
        std::cout << "ERROR::FREETYPE: Failed to load font: " << fontPath << std::endl;
        FT_Done_FreeType(ft);
        return;
    }
    FT_Set_Pixel_Sizes(face, 0, pixelSize);

    //each pixel is 1 byte so we have to change the alignment (opengl wants 4 by default)
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    //create all the textures at the start so we don't do it during the game
    for (std::size_t c = 0; c < characters.size(); c++) {
        //the font doesn't have bold, so we thicken the outlines
        const FT_Pos bold = pixelSize * 64 / 28; //in 1/64 of a pixel
        if (FT_Load_Char(face, c, FT_LOAD_NO_BITMAP) || FT_Outline_Embolden(&face->glyph->outline, bold)
            || FT_Render_Glyph(face->glyph, FT_RENDER_MODE_NORMAL)) {
            std::cout << "ERROR::FREETYPE: Failed to load Glyph" << std::endl;
            continue;
        }
        const FT_GlyphSlot glyph = face->glyph;
        Character& ch = characters[c];
        glGenTextures(1, &ch.texture);
        glBindTexture(GL_TEXTURE_2D, ch.texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, glyph->bitmap.width, glyph->bitmap.rows,
                     0, GL_RED, GL_UNSIGNED_BYTE, glyph->bitmap.buffer);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        ch.size = glm::ivec2(glyph->bitmap.width, glyph->bitmap.rows);
        ch.bearing = glm::ivec2(glyph->bitmap_left, glyph->bitmap_top);
        ch.advance = static_cast<unsigned int>(glyph->advance.x + bold);
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glBindTexture(GL_TEXTURE_2D, 0);
    FT_Done_Face(face);
    FT_Done_FreeType(ft);

    //we use one quad and move its corners for each letter
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), nullptr);
    glBindVertexArray(0);
}

TextRenderer::~TextRenderer() {
    for (const Character& ch : characters)
        glDeleteTextures(1, &ch.texture); //deleting texture 0 is fine
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

const TextRenderer::Character* TextRenderer::find(char c) const {
    unsigned char i = static_cast<unsigned char>(c);
    return i < characters.size() && characters[i].texture ? &characters[i] : nullptr;
}

void TextRenderer::setScreen(unsigned int width, unsigned int height) {
    screenWidth = static_cast<float>(width);
    shader.use();
    shader.setMat4("projection", glm::ortho(0.0f, screenWidth, 0.0f, static_cast<float>(height)));
}

void TextRenderer::draw(const std::string& text, float x, float y, float scale, glm::vec3 color) const {
    if (!VAO) //the font didn't load
        return;

    //turn on blending and turn off depth test just while we draw the text
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    shader.use();
    shader.setVec3("textColor", color);
    shader.setFloat("solid", 0.0f);
    glActiveTexture(GL_TEXTURE0);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    for (char c : text) {
        const Character* ch = find(c);
        if (!ch)
            continue;

        //corners of the quad for this letter (g, p etc. go under the line)
        float left = x + ch->bearing.x * scale;
        float bottom = y - (ch->size.y - ch->bearing.y) * scale;
        float right = left + ch->size.x * scale;
        float top = bottom + ch->size.y * scale;

        float vertices[6][4] = {
            { left,  top,    0.0f, 0.0f },
            { left,  bottom, 0.0f, 1.0f },
            { right, bottom, 1.0f, 1.0f },

            { left,  top,    0.0f, 0.0f },
            { right, bottom, 1.0f, 1.0f },
            { right, top,    1.0f, 0.0f }
        };
        glBindTexture(GL_TEXTURE_2D, ch->texture);
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        x += (ch->advance >> 6) * scale;
    }

    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

//it's in this class so we can reuse the quad and shader of the text
void TextRenderer::drawDiamond(float x, float y, float radius, glm::vec3 color, float alpha) const {
    if (!VAO)
        return;

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    shader.use();
    shader.setVec3("textColor", color);
    shader.setFloat("solid", alpha);
    //two triangles, counter-clockwise because of face culling
    const float vertices[6][4] = {
        { x - radius, y, 0, 0 }, { x, y - radius, 0, 0 }, { x + radius, y, 0, 0 },
        { x - radius, y, 0, 0 }, { x + radius, y, 0, 0 }, { x, y + radius, 0, 0 }
    };
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(0);
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

void TextRenderer::drawCentered(const std::string& text, float y, float scale, glm::vec3 color) const {
    draw(text, (screenWidth - width(text, scale)) / 2.0f, y, scale, color);
}

float TextRenderer::width(const std::string& text, float scale) const {
    float total = 0.0f;
    for (char c : text)
        if (const Character* ch = find(c))
            total += (ch->advance >> 6) * scale;
    return total;
}

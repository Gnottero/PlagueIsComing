#ifndef LETTER_H
#define LETTER_H

#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "render/gl_utils.h"
#include "render/shader_s.h"
#include "ui/text.h"

//shows an opened letter. the letters are txt files in resources/letters with an empty
//line between paragraphs. only ASCII, we don't load other characters from the font
class LetterView {
public:
    //draws a sheet of paper in the middle of the screen and writes on it
    //quad has to be a 1x1 createVerticalFlatQuad
    void draw(const Shader& shader, const TextRenderer& text, const Mesh& quad, unsigned int paperTexture,
              const std::string& content, unsigned int screenWidth, unsigned int screenHeight) {
        float height = screenHeight * 0.9f;
        float width = std::min(height * 0.75f, screenWidth * 0.95f);
        float centerX = screenWidth / 2.0f, centerY = screenHeight / 2.0f;
        float margin = width * 0.1f;

        //the paper, in pixel coordinates like the text
        glDisable(GL_DEPTH_TEST);
        shader.use();
        shader.setBool("unlit", true); // avoid calculating the lighing to improve visibility
        shader.setMat4("projection", glm::ortho(0.0f, (float)screenWidth, 0.0f, (float)screenHeight));
        shader.setMat4("view", glm::mat4(1.0f));
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(centerX, centerY, 0.0f));
        shader.setMat4("model", glm::scale(model, glm::vec3(width, height, 1.0f)));
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, paperTexture);
        drawMesh(quad);
        glEnable(GL_DEPTH_TEST);
        shader.setBool("unlit", false);

        //only redo the line splitting if the text or the window size changed
        if (content != lastContent || screenWidth != lastWidth || screenHeight != lastHeight) {
            lastContent = content;
            lastWidth = screenWidth;
            lastHeight = screenHeight;
            //shrink the text until it fits in the paper
            scale = height / 1300.0f;
            wrap(text, width - 2.0f * margin);
            while (lines.size() * 60.0f * scale > height - 2.0f * margin && scale > 0.1f) {
                scale *= 0.95f;
                wrap(text, width - 2.0f * margin);
            }
        }

        float y = centerY + height / 2.0f - margin - 48.0f * scale;
        for (const std::string& line : lines) {
            text.draw(line, centerX - width / 2.0f + margin, y, scale, glm::vec3(0.18f, 0.1f, 0.05f));
            y -= 60.0f * scale;
        }
    }

private:
    std::string lastContent;
    unsigned int lastWidth = 0, lastHeight = 0;
    std::vector<std::string> lines;
    float scale = 0.0f;

    //splits the text in lines that fit in maxWidth (keeps the empty ones)
    void wrap(const TextRenderer& text, float maxWidth) {
        lines.clear();
        std::istringstream paragraphs(lastContent);
        std::string paragraph;
        while (std::getline(paragraphs, paragraph)) {
            std::istringstream words(paragraph);
            std::string word, line;
            while (words >> word) {
                std::string longer = line.empty() ? word : line + " " + word;
                if (!line.empty() && text.width(longer, scale) > maxWidth) {
                    lines.push_back(line);
                    line = word;
                } else {
                    line = longer;
                }
            }
            lines.push_back(line);
        }
    }
};

#endif

#ifndef HUD_H
#define HUD_H

#include <string>
#include <vector>

#include <glm/glm.hpp>

#include "game/dialogue.h"
#include "game/interactable.h"
#include "ui/letter.h"
#include "ui/text.h"
#include "world/scene.h"

//the 2d stuff on top of the scene, has to be drawn last
class Hud {
public:
    //viewProjection and eye come from the camera, we need them to place the markers
    void draw(const Scene& scene, const Dialogue& dialogue, const std::vector<Interactable*>& objects,
              const Interactable* lookedAt, const glm::mat4& viewProjection, glm::vec3 eye,
              const std::string& key, unsigned int width, unsigned int height) {
        text.setScreen(width, height);

        //with a letter open we don't show crosshair, prompt or subtitles
        if (!dialogue.letter().empty()) {
            letter.draw(scene.shader, text, scene.quad, scene.paperTexture, dialogue.letter(), width, height);
            float scale = height / 2000.0f;
            std::string close = key + ") Close";
            text.draw(close, width - text.width(close, scale) - 20.0f, 20.0f, scale);
            return;
        }

        float scale = height / 1500.0f; //bigger window, bigger text
        text.drawCentered(".", height / 2.0f, scale); //crosshair

        for (const Interactable* object : objects) {
            if (!object->enabled || glm::distance(eye, object->position) > MARKER_RANGE)
                continue;
            glm::vec4 clip = viewProjection * glm::vec4(object->position, 1.0f);
            bool behind = clip.w <= 0.0f;
            if (behind && object != lookedAt)
                continue;
                
            glm::vec2 screen(width / 2.0f, height / 2.0f);
            if (!behind)
                screen *= glm::vec2(clip) / clip.w + 1.0f;

            if (object == lookedAt)
                drawPrompt(screen, key, object->action, scale, width, height);
            else
                drawMarker(screen, 20.0f * scale);
        }
        text.drawCentered(dialogue.subtitle(), height * 0.1f, scale); //draws nothing if it's empty
    }

private:
    static constexpr float MARKER_RANGE = 6.0f;
    const glm::vec3 gold{0.85f, 0.72f, 0.45f}, ink{0.05f, 0.04f, 0.04f}, ivory{0.96f, 0.93f, 0.85f};

    //small diamond with a gold border
    void drawMarker(glm::vec2 at, float radius) const {
        text.drawDiamond(at.x, at.y, radius, gold);
        text.drawDiamond(at.x, at.y, radius * 0.7f, ink, 0.85f);
        text.drawDiamond(at.x, at.y, radius * 0.25f, ivory);
    }

    void drawPrompt(glm::vec2 at, const std::string& key, const std::string& action,
                    float scale, unsigned int width, unsigned int height) const {
        float radius = 42.0f * scale;
        float gap = radius + 18.0f * scale;
        float actionWidth = text.width(action, scale);
        //keep it inside the screen, big objects can have the center outside
        at.x = glm::clamp(at.x, 2.0f * radius, width - gap - actionWidth - radius);
        at.y = glm::clamp(at.y, 2.0f * radius, height - 2.0f * radius);

        text.drawDiamond(at.x, at.y, radius, gold);
        text.drawDiamond(at.x, at.y, radius - 4.0f * scale, ink, 0.85f);
        float baseline = at.y - 16.0f * scale; //a bit below the middle so the letter looks centered
        text.draw(key, at.x - text.width(key, scale) / 2.0f, baseline, scale, ivory);

        float x = at.x + gap;
        text.draw(action, x + 2.0f * scale, baseline - 2.0f * scale, scale, ink); //shadow
        text.draw(action, x, baseline, scale, ivory);
    }

    TextRenderer text{"resources/fonts/MedievalSharp.ttf", 48};
    LetterView letter;
};

#endif

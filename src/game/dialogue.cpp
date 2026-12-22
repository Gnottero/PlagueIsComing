#include "game/dialogue.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <sstream>

#include <GLFW/glfw3.h>

//we have to ask for the "pulse" ALSA device (you need pipewire-pulse or pulseaudio),
//with the default one the game freezes forever in drop() on PipeWire
Dialogue::Dialogue()
#ifdef __APPLE__
    : engine(nullptr) {
#else
    : engine(irrklang::createIrrKlangDevice(irrklang::ESOD_ALSA, irrklang::ESEO_DEFAULT_OPTIONS, "pulse")) {
#endif
    if (!engine)
        return;
    //background music on loop. we start it paused so we can lower the volume before it plays
    const char* path = "resources/music/background.ogg";
    irrklang::ISound* music = engine->play2D(path, true, true);
    if (!music) {
        std::cout << "ERROR::AUDIO: Failed to play music: " << path << std::endl;
        return;
    }
    music->setVolume(0.15f); //goes from 0 to 1, the voices are at 1
    music->setIsPaused(false);
    music->drop(); //we don't need the pointer anymore, it keeps playing
}

void Dialogue::stopVoice() {
    if (!voiceSound)
        return;
    voiceSound->stop();
    voiceSound->drop();
    voiceSound = nullptr;
}

Dialogue::~Dialogue() {
    stopVoice();
    if (engine)
        engine->drop();
}

float Dialogue::play(const std::string& voice) {
    if (!engine)
        return 0.0f;
    stopVoice(); //stop the old voice line, the music keeps going
    std::string path = "resources/voice/" + voice + ".wav";
    //the last true gives us the ISound back, we need it to get the length
    voiceSound = engine->play2D(path.c_str(), false, false, true);
    if (!voiceSound) {
        std::cout << "ERROR::AUDIO: Failed to play sound: " << path << std::endl;
        return 0.0f;
    }
    float seconds = static_cast<irrklang::ik_s32>(voiceSound->getPlayLength()) / 1000.0f; //it's negative when irrKlang doesn't know
    return std::max(seconds, 0.0f);
}

//long lines stay on screen for more time. we show one line at a time and it doesn't wrap
void Dialogue::say(const std::string& text, const std::string& voice) {
    float duration = 2.0f + text.size() * 0.05f;
    if (!voice.empty())
        duration = std::max(duration, play(voice));
    line = text;
    lineEnd = static_cast<float>(glfwGetTime()) + duration;
}

void Dialogue::openLetter(const std::string& name, const std::string& remark, const std::string& remarkVoice) {
    std::string path = "resources/letters/" + name + ".txt";
    std::ifstream file(path);
    std::stringstream content;
    content << file.rdbuf();
    openedLetter = content.str();
    if (openedLetter.empty()) {
        std::cout << "ERROR::LETTER: Failed to load: " << path << std::endl;
        return;
    }
    closingRemark = remark;
    closingVoice = remarkVoice;
    lineEnd = 0.0f;
    play(name);
}

void Dialogue::closeLetter() {
    openedLetter.clear();
    stopVoice();
    if (!closingRemark.empty())
        say(closingRemark, closingVoice);
}

std::string Dialogue::subtitle() const {
    return glfwGetTime() < lineEnd ? line : "";
}
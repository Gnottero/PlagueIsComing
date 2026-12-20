#ifndef DIALOGUE_H
#define DIALOGUE_H

#include <string>

#include <irrKlang.h>

//voice lines, subtitles and the open letter
//the sound engine is in here too, so the music is also started from here
class Dialogue {
public:
    Dialogue();
    ~Dialogue();
    Dialogue(const Dialogue&) = delete;
    Dialogue& operator=(const Dialogue&) = delete;

    //says a line. voice is the file name in resources/voice (no extension),
    //leave it empty if you only want the subtitle
    void say(const std::string& line, const std::string& voice = "");

    //opens resources/letters/<name>.txt and plays resources/voice/<name>.wav while you read it
    //remark is what the player says after closing it (remarkVoice is its audio, same as say)
    void openLetter(const std::string& name, const std::string& remark = "", const std::string& remarkVoice = "");
    void closeLetter();

    //the text of the open letter, empty if no letter is open
    const std::string& letter() const { return openedLetter; }
    //the subtitle to show now, empty if nobody is talking
    std::string subtitle() const;

private:
    //null if there's no audio device, then the game just has no sound
    irrklang::ISoundEngine* engine;
    irrklang::ISound* voiceSound = nullptr; //the voice playing now, so we can stop it without stopping the music
    std::string line;
    float lineEnd = 0.0f; //when to remove the subtitle
    std::string openedLetter, closingRemark, closingVoice;

    void stopVoice();
    float play(const std::string& voice); //gives back the length in seconds (0 if we don't know it)
};

#endif

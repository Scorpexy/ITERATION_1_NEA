#ifndef AUDIO_PLAYER_H
#define AUDIO_PLAYER_H

#include <string>

#include "Album.h"

class AudioPlayer {
public:
    AudioPlayer();

    bool initialise();

    bool playAlbumSample(const Album& album);
    void stop();

    bool isPlaying() const;

    std::string getStatusMessage() const;

private:
    std::string statusMessage;
};

#endif
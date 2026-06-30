// this file is responsible to initialising the audio playing system (you could guess from the name)
// it plays a sample track (BLY_SAMPLE.mp3) when an album is slected, it stops any other audio playback
// and displays a "playing:" message on the screen for the renderer
// i decided to embed the sample audio into the program using bin2o
// all in all, a relatively simple class

#include "AudioPlayer.h"
#include <asndlib.h>
#include <mp3player.h>


#include "BLY_SAMPLE_mp3.h" // this header is automatically generated from the file location of the audio

AudioPlayer::AudioPlayer() { // the constructor, just sets the default message the user sees if they havent played music yet
    statusMessage = "A: Play selected album";
}

bool AudioPlayer::initialise() { // this function initialises the audio systems
    ASND_Init(); // this prepares the wii's audio output sys

    MP3Player_Init();
    MP3Player_Volume(255); // this sets the default vol. (change if too loud)

    statusMessage = "A: Play selected album";
    return true;
}

bool AudioPlayer::playAlbumSample(const Album& album) { // starts by stopping any existing audio from playing and plays the audio sample, and the selected album is passed into the subroutine so the display message can show the user what album they are playing
    stop();

    MP3Player_PlayBuffer(
        BLY_SAMPLE_mp3,
        BLY_SAMPLE_mp3_size,
        NULL
    );

    statusMessage = "Playing sample for: " + album.getDisplayName();
    return true;
}

void AudioPlayer::stop() { // simple function, stops the music playing if music is currently playing, and updates the display msg
    if (MP3Player_IsPlaying()) {
        MP3Player_Stop();
    }

    statusMessage = "Stopped";
}

bool AudioPlayer::isPlaying() const { // just a basic getter, checks if music is playing or not
    return MP3Player_IsPlaying();
}

std::string AudioPlayer::getStatusMessage() const { // another getter, this time used by Renderer, to display to user if music is playing
    return statusMessage;
}
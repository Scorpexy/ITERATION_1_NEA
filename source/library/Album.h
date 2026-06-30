#ifndef ALBUM_H
#define ALBUM_H

#include <string>
#include <grrlib.h>

class Album {
public:
    Album(
        const std::string& displayName,
        const std::string& shortName,
        const std::string& artist,
        const std::string& audioCode,
        u32 tileColour
    ) {
        this->displayName = displayName;
        this->shortName = shortName;
        this->artist = artist;
        this->audioCode = audioCode;
        this->tileColour = tileColour;
    }

    std::string getDisplayName() const {
        return displayName;
    }

    std::string getShortName() const {
        return shortName;
    }

    std::string getArtist() const {
        return artist;
    }

    std::string getAudioCode() const {
        return audioCode;
    }

    u32 getTileColour() const {
        return tileColour;
    }

private:
    std::string displayName;
    std::string shortName;
    std::string artist;
    std::string audioCode;
    u32 tileColour;
};

#endif

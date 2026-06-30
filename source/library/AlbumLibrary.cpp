// this is definitely the most "unique" i suppose class so far, it stores the different albums that are displayed in the grids
// each album is defined in this format: display name, shorthand name, artist, audio filename, and the colourscheme of the tile

#include "AlbumLibrary.h"


AlbumLibrary::AlbumLibrary() { // basic constructor, just loads the defined albums below when a new grid is created
    loadDefaultAlbums();
}

void AlbumLibrary::loadDefaultAlbums() { // not too much to say, as I explained how these are defined above . . .
    albums.clear(); // clears old grid (if any) when grid is created, not v useful for now but was easy to implement

    albums.push_back(Album("The College Dropout", "TCD", "Kanye West", "SAMPLE", RGBA(189, 126, 80, 255)));
    albums.push_back(Album("Late Registration", "LR", "Kanye West", "SAMPLE", RGBA(120, 95, 70, 255)));
    albums.push_back(Album("Graduation", "GRAD", "Kanye West", "SAMPLE", RGBA(130, 95, 210, 255)));
    albums.push_back(Album("808s & Heartbreak", "808s", "Kanye West", "SAMPLE", RGBA(160, 170, 190, 255)));

    albums.push_back(Album("MBDTF", "MBDTF", "Kanye West", "SAMPLE", RGBA(190, 45, 45, 255)));
    albums.push_back(Album("Yeezus", "YEEZUS", "Kanye West", "SAMPLE", RGBA(180, 180, 180, 255)));
    albums.push_back(Album("The Life of Pablo", "TLOP", "Kanye West", "SAMPLE", RGBA(240, 120, 45, 255)));
    albums.push_back(Album("Ye", "YE", "Kanye West", "SAMPLE", RGBA(110, 150, 110, 255)));

    albums.push_back(Album("Jesus Is King", "JIK", "Kanye West", "SAMPLE", RGBA(45, 85, 190, 255)));
    albums.push_back(Album("Donda", "DONDA", "Kanye West", "SAMPLE", RGBA(35, 35, 35, 255)));
    albums.push_back(Album("Vultures 1", "V1", "Y$", "SAMPLE", RGBA(80, 80, 80, 255)));
    albums.push_back(Album("Bully", "BULLY", "Kanye West", "SAMPLE", RGBA(210, 205, 120, 255)));
}

int AlbumLibrary::getAlbumCount() const { // does what it says on the tin, returns the amount of albums for the grid
    return albums.size();
}

bool AlbumLibrary::isValidIndex(int index) const { // this checks if an album index within range of the vector which i placed the albums in, it just prevents the app tryna access an album which doesnt exist
    return index >= 0 && index < getAlbumCount();
}

const Album& AlbumLibrary::getAlbum(int index) const { // this function returns the album at the selected index, if an album cannot be found, the album at the first index is returned as a failsafe
    if (isValidIndex(index)) {
        return albums[index];
    }

    return albums[0];
}

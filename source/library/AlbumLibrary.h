#ifndef ALBUM_LIBRARY_H
#define ALBUM_LIBRARY_H

#include <vector>
#include "Album.h"

class AlbumLibrary {
public:
    AlbumLibrary();

    void loadDefaultAlbums();

    int getAlbumCount() const;
    bool isValidIndex(int index) const;

    const Album& getAlbum(int index) const;

private:
    std::vector<Album> albums;
};

#endif

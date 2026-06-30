#ifndef RENDERER_H
#define RENDERER_H

#include <string>

#include <grrlib.h>
#include "AlbumLibrary.h"

class Renderer {
public:
    Renderer();

    bool initialise();

    void drawTitleScreen();
    void drawAlbumGrid(
        const AlbumLibrary& albumLibrary,
        int selectedIndex,
        const std::string& statusMessage
    );

    void drawBlankScreen();

    void shutdown();

private:
    GRRLIB_texImg* titleLogoTexture;
    GRRLIB_texImg* titlePromptTexture;
    GRRLIB_ttfFont* mainFont;

    void drawAlbumTile(float x, float y, const Album& album, bool selected);

    static const int SCREEN_WIDTH = 640;
    static const int SCREEN_HEIGHT = 480;

    static constexpr float TITLE_LOGO_SCALE_X = 0.62f;
    static constexpr float TITLE_LOGO_SCALE_Y = 0.70f;
    static constexpr float TITLE_LOGO_Y = 150.0f;

    static constexpr float TITLE_PROMPT_SCALE_X = 0.42f;
    static constexpr float TITLE_PROMPT_SCALE_Y = 0.50f;
    static constexpr float TITLE_PROMPT_Y = 385.0f;

    static const int GRID_COLUMNS = 4;

    static constexpr float GRID_START_X = 39.0f;
    static constexpr float GRID_START_Y = 72.0f;

    static constexpr float TILE_WIDTH = 118.0f;
    static constexpr float TILE_HEIGHT = 68.0f;

    static constexpr float TILE_GAP_X = 25.0f;
    static constexpr float TILE_GAP_Y = 48.0f;
};

#endif
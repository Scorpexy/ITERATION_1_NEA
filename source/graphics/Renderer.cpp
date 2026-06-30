// this is by far the longest class with over 200 lines (although most of it just me drawing rectangles!)
// so this class is responible for the drawing of everything you see on screen
// similar to p5.js when you wanted a rectangle drawn, this is just a class w/ a bunch of that!
#include "Renderer.h"

#include "title_logo_png.h"
#include "title_prompt_png.h"
#include "font_ttf.h"

Renderer::Renderer() { // basic constructor which we've seen time and time again
    titleLogoTexture = nullptr;
    titlePromptTexture = nullptr; // nullptr basically just means it assumes it hasn't been drawn correctly
    mainFont = nullptr;
}

bool Renderer::initialise() { // this initialises the GRRLIB graphics library which I use extensively (to draw said rectangles), it also loads the other visual assets (logo, pointer, the font)
    GRRLIB_Init();

    titleLogoTexture = GRRLIB_LoadTexture(title_logo_png);
    titlePromptTexture = GRRLIB_LoadTexture(title_prompt_png);

    mainFont = GRRLIB_LoadTTF(font_ttf, font_ttf_size);

    return true;
}

void Renderer::drawTitleScreen() { // this is responsible for, well, drawing the titlescreen, it starts by drawing a whie background, and my custom logo and instruction images
    GRRLIB_FillScreen(RGBA(245, 245, 245, 255));

    if (titleLogoTexture != nullptr) {
        float logoWidth = titleLogoTexture->w * TITLE_LOGO_SCALE_X;
        float logoX = (SCREEN_WIDTH - logoWidth) / 2.0f;

        GRRLIB_DrawImg(
            logoX,
            TITLE_LOGO_Y,
            titleLogoTexture,
            0,
            TITLE_LOGO_SCALE_X,
            TITLE_LOGO_SCALE_Y,
            RGBA(255, 255, 255, 255)
        );
    }

    if (titlePromptTexture != nullptr) {
        float promptWidth = titlePromptTexture->w * TITLE_PROMPT_SCALE_X;
        float promptX = (SCREEN_WIDTH - promptWidth) / 2.0f;

        GRRLIB_DrawImg(
            promptX,
            TITLE_PROMPT_Y,
            titlePromptTexture,
            0,
            TITLE_PROMPT_SCALE_X,
            TITLE_PROMPT_SCALE_Y,
            RGBA(255, 255, 255, 255)
        );
    }
}

void Renderer::drawAlbumGrid( // this draws the next part of the of the program: the album tiles, the display texts etc
    const AlbumLibrary& albumLibrary,
    int selectedIndex,
    const std::string& statusMessage
) {
    GRRLIB_FillScreen(RGBA(245, 245, 245, 255));

    if (mainFont != nullptr) {
        GRRLIB_PrintfTTF(
            38,
            24,
            mainFont,
            "Albums",
            28,
            RGBA(90, 90, 90, 255)
        );

        GRRLIB_PrintfTTF(
            405,
            32,
            mainFont,
            "A: Play   B: Stop   HOME: Exit",
            11,
            RGBA(130, 130, 130, 255)
        );
    } // those two used GRRLIB to draw the text with my custom font up top

    int albumCount = albumLibrary.getAlbumCount();

    for (int i = 0; i < albumCount; i++) {
        int row = i / GRID_COLUMNS;
        int column = i % GRID_COLUMNS;

        float x = GRID_START_X + column * (TILE_WIDTH + TILE_GAP_X);
        float y = GRID_START_Y + row * (TILE_HEIGHT + TILE_GAP_Y);

        bool selected = (i == selectedIndex); // this is some more interesting code! the selectedIndex controls which album tile should be highlighted

        drawAlbumTile(x, y, albumLibrary.getAlbum(i), selected);
    }

    if (mainFont != nullptr && albumLibrary.isValidIndex(selectedIndex)) {
        const Album& selectedAlbum = albumLibrary.getAlbum(selectedIndex);

        std::string selectedText = "Selected: " + selectedAlbum.getDisplayName();

        GRRLIB_PrintfTTF(
            38,
            424,
            mainFont,
            selectedText.c_str(),
            14,
            RGBA(80, 80, 80, 255)
        );

        GRRLIB_PrintfTTF(
            38,
            446,
            mainFont,
            statusMessage.c_str(), // provided by the AudioPlayer class and tells the user whether music is playing or not, or if its even ready
            13,
            RGBA(80, 120, 160, 255)
        );
    }
}

void Renderer::drawAlbumTile(float x, float y, const Album& album, bool selected) { // this functiond draws the actual tiles at the given coordinates, each tile has a shadow, a main panel, a slightly brighter inner panel and a border, as well as descriptive text. if the aforementioned "selectedIndex" is true, the blue outline is also drawn
    u32 shadowColour = RGBA(200, 200, 200, 255);
    u32 borderColour = RGBA(150, 150, 150, 255);
    u32 selectedColour = RGBA(70, 160, 230, 255);
    u32 whiteColour = RGBA(255, 255, 255, 255);
    u32 textColour = RGBA(80, 80, 80, 255);

    GRRLIB_Rectangle(
        x + 4,
        y + 5,
        TILE_WIDTH,
        TILE_HEIGHT,
        shadowColour,
        true
    );

    GRRLIB_Rectangle(
        x,
        y,
        TILE_WIDTH,
        TILE_HEIGHT,
        album.getTileColour(),
        true
    );

    GRRLIB_Rectangle(
        x + 8,
        y + 8,
        TILE_WIDTH - 16,
        TILE_HEIGHT - 16,
        RGBA(255, 255, 255, 70),
        true
    );

    GRRLIB_Rectangle(
        x,
        y,
        TILE_WIDTH,
        TILE_HEIGHT,
        borderColour,
        false
    );

    if (selected) {
        GRRLIB_Rectangle(
            x - 4,
            y - 4,
            TILE_WIDTH + 8,
            TILE_HEIGHT + 8,
            selectedColour,
            false
        );

        GRRLIB_Rectangle(
            x - 7,
            y - 7,
            TILE_WIDTH + 14,
            TILE_HEIGHT + 14,
            selectedColour,
            false
        );
    }

    if (mainFont != nullptr) {
        GRRLIB_PrintfTTF(
            x + 16,
            y + 22,
            mainFont,
            album.getShortName().c_str(),
            17,
            whiteColour
        );

        GRRLIB_PrintfTTF(
            x + 2,
            y + TILE_HEIGHT + 8,
            mainFont,
            album.getDisplayName().c_str(),
            10,
            textColour
        );
    }
}

void Renderer::drawBlankScreen() { // this draws the plain white screen, not necessarily needed anymore as it was just for testing transitions.
    GRRLIB_FillScreen(RGBA(255, 255, 255, 255));
}

void Renderer::shutdown() { // this subroutine unloads all the textures and fonts used by the program, and then shuts down GRRLIB before the program exits
    if (titleLogoTexture != nullptr) {
        GRRLIB_FreeTexture(titleLogoTexture);
        titleLogoTexture = nullptr;
    }

    if (titlePromptTexture != nullptr) {
        GRRLIB_FreeTexture(titlePromptTexture);
        titlePromptTexture = nullptr;
    }

    if (mainFont != nullptr) {
        GRRLIB_FreeTTF(mainFont);
        mainFont = nullptr;
    }

    GRRLIB_Exit();
}
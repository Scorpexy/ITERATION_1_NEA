/* this is the main class, it just intialises the wii remote input, the general rendering of graphics and the other classes. It contains the state controller, and allows the user to transition from the title screen to the album grid.*/


#include <grrlib.h>
#include <wiiuse/wpad.h>

#include "Renderer.h"
#include "AlbumLibrary.h"
#include "AudioPlayer.h"
#include "pointer_png.h"

const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

const int GRID_COLUMNS = 4;

const float POINTER_SCALE = 0.14f;

enum ScreenState {
    TITLE_SCREEN,
    ALBUM_GRID_SCREEN
};

int main() { /*as above, will annotate the specific parts below*/
    WPAD_Init();
    WPAD_SetDataFormat(WPAD_CHAN_0, WPAD_FMT_BTNS_ACC_IR);  /*this part initialises the wii remote input the the IR pointer*/
    WPAD_SetVRes(WPAD_CHAN_0, SCREEN_WIDTH, SCREEN_HEIGHT);

    Renderer renderer; // creates the renderer

    if (!renderer.initialise()) {
        return 1;
    }

    AlbumLibrary albumLibrary; // this loads the album data

    AudioPlayer audioPlayer;
    audioPlayer.initialise();

    GRRLIB_texImg* pointerTexture = GRRLIB_LoadTexture(pointer_png); // this part loads the wii pointer texture

    bool running = true;
    ScreenState currentScreen = TITLE_SCREEN;

    int selectedAlbumIndex = 0;

    while (running) {
        WPAD_ScanPads();

        u32 buttonsPressed = WPAD_ButtonsDown(WPAD_CHAN_0);
        u32 buttonsHeld = WPAD_ButtonsHeld(WPAD_CHAN_0);

        if (buttonsPressed & WPAD_BUTTON_HOME) {
            running = false;
        }

        if (currentScreen == TITLE_SCREEN) { // these are the controls which allow user to transition to the grid
            if ((buttonsHeld & WPAD_BUTTON_A) && (buttonsHeld & WPAD_BUTTON_B)) {
                currentScreen = ALBUM_GRID_SCREEN;
            }
        } else if (currentScreen == ALBUM_GRID_SCREEN) { // controls the album grid section (play, move, exit etc...)
            int albumCount = albumLibrary.getAlbumCount();

            if (buttonsPressed & WPAD_BUTTON_RIGHT) {
                if ((selectedAlbumIndex % GRID_COLUMNS) < GRID_COLUMNS - 1 &&
                    selectedAlbumIndex + 1 < albumCount) {
                    selectedAlbumIndex++;
                }
            }

            if (buttonsPressed & WPAD_BUTTON_LEFT) {
                if ((selectedAlbumIndex % GRID_COLUMNS) > 0) {
                    selectedAlbumIndex--;
                }
            }

            if (buttonsPressed & WPAD_BUTTON_DOWN) {
                if (selectedAlbumIndex + GRID_COLUMNS < albumCount) {
                    selectedAlbumIndex += GRID_COLUMNS;
                }
            }

            if (buttonsPressed & WPAD_BUTTON_UP) {
                if (selectedAlbumIndex - GRID_COLUMNS >= 0) {
                    selectedAlbumIndex -= GRID_COLUMNS;
                }
            }

            if (buttonsPressed & WPAD_BUTTON_A) {
                if (albumLibrary.isValidIndex(selectedAlbumIndex)) {
                    const Album& selectedAlbum = albumLibrary.getAlbum(selectedAlbumIndex);
                    audioPlayer.playAlbumSample(selectedAlbum);
                }
            }

            if (buttonsPressed & WPAD_BUTTON_B) {
                audioPlayer.stop();
            }
        }

        ir_t pointer; // this part reads and returns the wii pointer position
        WPAD_IR(WPAD_CHAN_0, &pointer);

        if (currentScreen == TITLE_SCREEN) {
            renderer.drawTitleScreen();
        } else if (currentScreen == ALBUM_GRID_SCREEN) {
            renderer.drawAlbumGrid(
                albumLibrary,
                selectedAlbumIndex,
                audioPlayer.getStatusMessage()
            );
        }


        if (pointer.valid && pointerTexture != nullptr) {
            float pointerWidth = pointerTexture->w * POINTER_SCALE;
            float pointerHeight = pointerTexture->h * POINTER_SCALE;

            GRRLIB_DrawImg(
                pointer.x - pointerWidth / 2.0f,
                pointer.y - pointerHeight / 2.0f,
                pointerTexture,
                0,
                POINTER_SCALE,
                POINTER_SCALE,
                RGBA(255, 255, 255, 255)
            );
        }

        GRRLIB_Render();
    }

    audioPlayer.stop(); // this part stops any playing audio while shutting down

    if (pointerTexture != nullptr) {
        GRRLIB_FreeTexture(pointerTexture);
        pointerTexture = nullptr;
    }

    renderer.shutdown(); // this bit disables the renderer and graphics in general

    return 0;
}

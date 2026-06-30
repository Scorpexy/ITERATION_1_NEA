# WiiAudioPlayer Iteration 1

This build uses an embedded MP3 sample.

Flow:
1. Title screen.
2. Press A+B to enter the album grid.
3. Use the D-pad to move between album tiles.
4. Press A on any album to play `data/audio/BLY_SAMPLE.mp3`.
5. Press B to stop playback.
6. Press HOME to exit.

Build from devkitPro MSYS2:

```bash
cd '/c/college/A-Level-Computer-Science/!NEA/Project/ITERATION1'
rm -rf build boot.dol boot.elf boot.map
make
```

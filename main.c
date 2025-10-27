#include "gba.h"
#include "mode0.h"
#include "sprites.h"
#include "print.h"
#include "spritesheet.h"
#include "game.h"
#include "level1.h"
#include "level2.h"
#include "tiles.h"

enum {
    START,
    LEVEL1,
    LEVEL2,
    PAUSE,
    LOSE
};
int state;

// Prototypes
void initialize();
void goToStart();
void start();
void goToLevel1();
void level1();
void goToLevel2();
void level2();
void goToPause();
void pause();
void goToWin();
void win();
void goToLose();
void lose();

// buttons 
unsigned short buttons;
unsigned short oldButtons;

int main() {
    initialize();

    while (1) {
        // update button variables
        oldButtons = buttons;
        buttons = REG_BUTTONS;

        // state machine
        switch (state) {
            case START:
                start();
                break;
            case LEVEL1:
                level1();
                break;
            case LEVEL2:
                break;
            case PAUSE:
                pause();
                break;
            case LOSE:
                break;
        }
    }
}

void initialize() {
    mgba_open();

    REG_DISPCTL = MODE(0) | BG_ENABLE(0) | SPRITE_ENABLE; 

    REG_BG0CNT = BG_CHARBLOCK(0) | BG_SCREENBLOCK(8) | BG_SIZE_SMALL | BG_4BPP | 3;

    DMANow(3, (volatile void*)spritesheetTiles, (volatile void*)&CHARBLOCK[4], spritesheetTilesLen / 2); 
    DMANow(3, (volatile void*)spritesheetPal, SPRITE_PAL, spritesheetPalLen / 2); // Load Sprite Palette

    hideSprites(); 
    DMANow(3, shadowOAM, OAM, 128 * 4); 

    goToStart();

}

void goToStart() {
    waitForVBlank();
    state = START;
}

void start() {
    waitForVBlank();

    if (BUTTON_PRESSED(BUTTON_START)) {
        initGame(); 
        goToLevel1();
    }
}

void goToLevel1() {
    state = LEVEL1;
}

void level1() {
    updatePlayer();
    drawGame();

    if (BUTTON_PRESSED(BUTTON_START)) {
        goToPause();
    }
}

void goToPause() {
    state = PAUSE;
}

void pause() {
    waitForVBlank();

    if (BUTTON_PRESSED(BUTTON_START)) {
        goToLevel1();
    }
}
#include "gba.h"
#include "game.h"
#include "mode0.h"
#include "sprites.h"
#include "print.h"
#include "spritesheet.h"
#include "level1.h"
#include "level2.h"
#include "tiles.h"
#include "level1Collision.h"
#include "level2Collision.h"

// Collision Map colorAt function
int colorAt(int x, int y, const char* map, int map_width){
  return map[x + map_width*y];
}

// Direction
typedef enum {RIGHT, LEFT} DIRECTION;

// Define the player variable
PLAYER player;

// Initialize player position and basic attributes
void initGame() {
    initPlayer();

    DMANow(3, (volatile void*)tilesPal, BG_PALETTE, tilesPalLen / 2); 
    DMANow(3, (volatile void*)tilesTiles, (volatile void*)&CHARBLOCK[0], tilesTilesLen / 2);
    DMANow(3, (volatile void*)level1Map, (volatile void*)&SCREENBLOCK[8], level1Len / 2);
    DMANow(3, (volatile void*)level2Map, (volatile void*)&SCREENBLOCK[16], level2Len / 2); 

}

void initPlayer() {
    player.x = 100;
    player.y = 10;
    player.xVel = 0;
    player.yVel = 0;
    player.width = 16;
    player.height = 16;
    player.oamIndex = 0; 
    player.timeUntilNextFrame = 10;
    player.direction = RIGHT;
    player.isAnimating = 0;
    player.currentFrame = 0;
    player.numFrames = 3;

    player.isClimbing = 0;
    player.lives = 3;
    player.keyFound = 0;
}

void updatePlayer() {
    player.isAnimating = 0;

    int leftX = player.x;
    int rightX = player.x + player.width - 1;
    int topY = player.y;
    int bottomY = player.y + player.height - 1;

    if (BUTTON_HELD(BUTTON_LEFT)) {
        player.isAnimating = 1;
        player.direction = LEFT;
        if (colorAt(leftX - 1, topY, (char*)level1CollisionBitmap,256) && colorAt(leftX - 1, bottomY, (char*)level1CollisionBitmap, 256)) {
            player.x -= 1;
        }
    }
    if (BUTTON_HELD(BUTTON_RIGHT)) {
        player.isAnimating = 1;
        player.direction = RIGHT;
        if (colorAt(rightX + 1, topY, (char*)level1CollisionBitmap, 256) && colorAt(rightX + 1, bottomY, (char*)level1CollisionBitmap, 256)) {
            player.x += 1;
        }
    }

    if (player.isAnimating) {
        --player.timeUntilNextFrame;
        if (player.timeUntilNextFrame == 0) {
            player.currentFrame = (player.currentFrame + 1) % player.numFrames;
            player.timeUntilNextFrame = 10;
        }
    } else {
        player.currentFrame = 0;
        player.timeUntilNextFrame = 10;
    }
}

// Draw just the player sprite
void drawGame() {

    if (player.direction == RIGHT) {
        shadowOAM[player.oamIndex].attr0 = ATTR0_REGULAR | ATTR0_Y(player.y) | ATTR0_WIDE | ATTR0_4BPP;
        shadowOAM[player.oamIndex].attr1 = ATTR1_X(player.x) | ATTR1_MEDIUM;
        shadowOAM[player.oamIndex].attr2 = ATTR2_TILEID(player.currentFrame * 4, 0) | ATTR2_PALROW(0);
    } else {
        shadowOAM[player.oamIndex].attr0 = ATTR0_REGULAR | ATTR0_Y(player.y) | ATTR0_WIDE | ATTR0_4BPP;
        shadowOAM[player.oamIndex].attr1 = ATTR1_HFLIP | ATTR1_X(player.x) | ATTR1_MEDIUM;
        shadowOAM[player.oamIndex].attr2 = ATTR2_TILEID(player.currentFrame * 4, 0) | ATTR2_PALROW(0);
    }

    waitForVBlank();
    DMANow(3, shadowOAM, OAM, 128*4);
}


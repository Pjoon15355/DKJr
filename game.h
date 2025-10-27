#ifndef GAME_H
#define GAME_H

#include "gba.h"

typedef struct {
    int x;
    int y;
    int xVel;
    int yVel;
    int width;
    int height;

    int timeUntilNextFrame;
    int direction;
    int isAnimating;
    int currentFrame;
    int numFrames;

    int isClimbing;
    int lives;
    int keyFound;

    u8 oamIndex;
} PLAYER;

extern PLAYER player;

// --- Prototypes ---
void initGame();
void initPlayer();
void updatePlayer();
void drawPlayer();
void drawGame();

#endif // GAME_H


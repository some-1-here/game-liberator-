#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>
#include "globals.h"

typedef struct {
        int Xpos;
        int Ypos;
        int size;
        float speed;
        int Xold;
        int Yold;
} Player;
/*
typedef enum {
        STATE_PLAYING,
        STATE_TERMINAL,
        STATE_LIBERATED
} liberatedState;
*/
void PlayerInitialising(Player *p);

#endif

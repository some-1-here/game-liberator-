#ifndef GLOBALS_H
#define GLOBALS_H

//#include "player.h"

#define WINDOW_HEIGHT 660
#define WINDOW_WIDTH 480

#define DESIRED_SPEED 180
#define FPS 60

extern const float relativeSpeed;
extern const float fps;

typedef enum {
        STATE_PLAYING,
        STATE_TERMINAL,
        STATE_LIBERATED
} liberatedState;


extern liberatedState liberatedstate;

#endif

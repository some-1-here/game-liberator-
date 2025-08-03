#ifndef MAP_H
#define MAP_H

#include <SDL2/SDL.h>

#define GRID_COLS 48
#define GRID_ROWS 66
#define TILE_SIZE 10

#define MAX_TILE 999
extern SDL_Rect norm[MAX_TILE];
extern SDL_Rect term[MAX_TILE];
extern int norm_count;
extern int term_count;


extern int map[GRID_ROWS][GRID_COLS];

void loadMap(const char *filename, int map[GRID_ROWS][GRID_COLS]);
void mapInit();

#endif

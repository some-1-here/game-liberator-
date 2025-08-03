#include "map.h"
#include <stdio.h>

int map[GRID_ROWS][GRID_COLS] = {0};
int norm_count = 0;
int term_count = 0;

SDL_Rect norm[MAX_TILE];
SDL_Rect term[MAX_TILE];

void loadMap(const char *filename, int map[GRID_ROWS][GRID_COLS]){
        FILE *file = fopen(filename, "r");
        for (int rows = 0; rows < GRID_ROWS; rows++) {
                for (int cols = 0; cols < GRID_COLS; cols++) {
                        fscanf(file, "%d", &map[rows][cols]);
                }
        }
        fclose(file);

}

void mapInit() {

// set map up
        // set the map array up
        for (int row = 0; row < GRID_ROWS; row++) {
                for (int col = 0; col < GRID_COLS; col++) {
                        if (map[row][col] == 1) {
                        norm[norm_count++] = (SDL_Rect){col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE};
                        }
                        if (map[row][col] == 2) {
                        term[term_count++] = (SDL_Rect){col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE};
                        }
                }
        }
}

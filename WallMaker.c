#include <SDL2/SDL.h>
#include <stdbool.h>

#define WINDOW_HEIGHT 660
#define WINDOW_WIDTH 480

#define TILE_SIZE 10
#define GRID_COLS 48
#define GRID_ROWS 66

int tileType = 1;

int map[GRID_ROWS][GRID_COLS] = {0};

void saveMap(const char *filename, int map[GRID_ROWS][GRID_COLS]) {
	FILE *file = fopen(filename, "w");

	for (int row = 0; row < GRID_ROWS; row++) {
		for (int cols = 0; cols < GRID_COLS; cols++) {
			fprintf(file, "%d", map[row][cols]);
			if (cols <GRID_COLS - 1){
				fprintf(file, " ");
			}
		}
		fprintf(file, "\n");
	}
	fclose(file);
}

int mouseX;
int mouseY;

int main() {

// init window and everything
SDL_Init(SDL_INIT_VIDEO);
SDL_Window *window = SDL_CreateWindow("liberator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

bool running = true;
SDL_Event event;

while (running) {
    // 1. Handle events
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running = false;
        }

	if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_s) {
		saveMap("level", map);
	}
	if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_1) {
		tileType = 1;
        }
	if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_2) {
		tileType = 2;
        }
	if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_0) {
                tileType = 0;
        }



	   Uint32 mouseState = SDL_GetMouseState(&mouseX, &mouseY);
	   if (mouseState & SDL_BUTTON(SDL_BUTTON_LEFT)) {
  //          mouseX = event.button.x;
//            mouseY = event.button.y;
            int col = mouseX / TILE_SIZE;
            int row = mouseY / TILE_SIZE;

            map[row][col] = tileType;
        }
    }

    // 2. Clear screen
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);SDL_RenderClear(renderer);

    // 3. Draw tiles
	for (int row = 0; row < GRID_ROWS; row++) {
		for (int col = 0; col < GRID_COLS; col++) {
			SDL_Rect tile = { col * TILE_SIZE, row * TILE_SIZE, TILE_SIZE, TILE_SIZE };

 			if (map[row][col] == 1) {
               		SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
                	SDL_RenderFillRect(renderer, &tile);
            		}

			if (map[row][col] == 2) {
			SDL_SetRenderDrawColor(renderer, 20, 20, 120, 255);
			SDL_RenderFillRect(renderer, &tile);
			}

         		SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);SDL_RenderDrawRect(renderer, &tile);
		}
	}

        // 4. Present rendered frame
        SDL_RenderPresent(renderer);

        // 5. Optional: Add frame delay (for stability)
	SDL_Delay(16); // ~60 FPS
}
// fully quit everything once termintated
SDL_DestroyRenderer(renderer);
SDL_DestroyWindow(window);
SDL_Quit();

return 0;
}


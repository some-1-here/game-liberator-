#include <SDL2/SDL.h>
#include <stdbool.h>
#include <SDL2/SDL_ttf.h>
#include "player.h"
#include "map.h"
#include "globals.h"
#include "liberated.h"
#include "terminal.h"

liberatedState liberatedstate = STATE_PLAYING;
#define MAX_ENEMIES 1

typedef struct {
        int Xpos;
        int Ypos;
        int size;
} Enemy;


int main() {

// init window and everything
SDL_Init(SDL_INIT_VIDEO);
SDL_Window *window = SDL_CreateWindow("liberator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);
loadMap("level", map);
TTF_Init();
TTF_Font *font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 48);

mapInit();
Player player;
PlayerInitialising(&player);
Enemy enemies[MAX_ENEMIES];

// start running
bool running = true;
SDL_Event event;

// main game loop
while (running) {

	// checks for main commands such as quiting
	while (SDL_PollEvent(&event)) {
		if (event.type == SDL_QUIT) {
			running = false;
		}
		else if (event.type == SDL_KEYDOWN) {
			if (event.key.keysym.sym == SDLK_ESCAPE) {
				running = false;
			}
		}
	}


	// checks keybaord presses. much faster and gamer-friendly
	const Uint8 *keystates = SDL_GetKeyboardState(NULL);
	player.Xold = player.Xpos;
	player.Yold = player.Ypos;
	// moving player
	if (keystates[SDL_SCANCODE_UP]) {
        	player.Ypos -= relativeSpeed;
        }
        if (keystates[SDL_SCANCODE_DOWN]) {
                player.Ypos += relativeSpeed;
        }
        if (keystates[SDL_SCANCODE_LEFT]) {
                player.Xpos -= relativeSpeed;
        }
        if (keystates[SDL_SCANCODE_RIGHT]) {
                player.Xpos += relativeSpeed;
        }

	if (player.Xpos < 0 || player.Xpos + player.size > WINDOW_WIDTH) {
		player.Xpos = player.Xold;
	}
	if (player.Ypos < 0 || player.Ypos + player.size > WINDOW_HEIGHT) {
		player.Ypos = player.Yold;
	}

	// create a real Rect for player and test for collisions
	SDL_Rect playerRect = {player.Xpos, player.Ypos, player.size, player.size};

	for (int i = 0; i < norm_count; i++) {
		if (SDL_HasIntersection(&playerRect, &norm[i])) {
			player.Xpos = player.Xold;
			player.Ypos = player.Yold;
		}
	}
	for (int i = 0; i < term_count; i++) {
                if(SDL_HasIntersection(&playerRect, &term[i])) {
                        player.Xpos = player.Xold;
                        player.Ypos = player.Yold;
			liberatedstate = STATE_TERMINAL;
			if (liberatedstate == STATE_TERMINAL){
				terminalWindow();
			}
			if (liberatedstate == STATE_LIBERATED) {
				liberatedScreen(renderer, font);
				SDL_Delay(3000);
			}
			break;
                }
        }


	// save old player position as new one
	player.Xold = player.Xpos;
	player.Yold = player.Ypos;

	// tetsing enemy positions
	enemies[0].Xpos = 470;
	enemies[0].Ypos = 650;
	enemies[0].size = 20;

	for (int i = 0; i < 1; i++) {
		SDL_Rect enemyRect = { enemies[i].Xpos, enemies[i].Ypos, enemies[i].size, enemies[i].size };
		SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
        	SDL_RenderFillRect(renderer, &enemyRect);
	};

	// set render to black and fill screen with black
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	// draw the actual map array
	for (int i = 0; i < norm_count; i++) {
		SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
		SDL_RenderFillRect(renderer, &norm[i]);
	}

	for (int i = 0; i < term_count; i++) {
                SDL_SetRenderDrawColor(renderer, 20, 20, 110, 255);
                SDL_RenderFillRect(renderer, &term[i]);
        }

	for (int i = 0; i < 1; i++) {
                SDL_Rect enemyRect = { enemies[i].Xpos, enemies[i].Ypos, enemies[i].size, enemies[i].size };
                SDL_SetRenderDrawColor(renderer, 200, 0, 0, 255);
                SDL_RenderFillRect(renderer, &enemyRect);
        };


	// update player data, gets colours ready then draws them
	SDL_Rect rect = { player.Xpos, player.Ypos, player.size, player.size};
	SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
	SDL_RenderFillRect(renderer, &rect);

	// actually makes the renderer visible and so is drawn
	SDL_RenderPresent(renderer);

	SDL_Delay(fps);

}

// fully quit everything once termintated
SDL_DestroyRenderer(renderer);
SDL_DestroyWindow(window);
SDL_Quit();

return 0;

}

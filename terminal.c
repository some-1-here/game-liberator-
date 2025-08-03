#include "terminal.h"

void terminalWindow() {
    TTF_Font *font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 10);


    // 1. Create the terminal window
    SDL_Window *terminalWindow = SDL_CreateWindow(
        "Terminal Access",
        SDL_WINDOWPOS_CENTERED + 800,
        SDL_WINDOWPOS_CENTERED,
        400, 200,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer *terminalRenderer = SDL_CreateRenderer(
        terminalWindow, -1, 0
    );

    // 2. Render the text/message
    SDL_SetRenderDrawColor(terminalRenderer, 0, 0, 0, 255);
    SDL_RenderClear(terminalRenderer);

    SDL_Color green = {0, 255, 0, 255};
    SDL_Surface *textSurface = TTF_RenderText_Solid(
        font, "OVERRIDE SECURITY?\n[Y] Yes  [N] No", green
    );
       SDL_Texture *textTexture = SDL_CreateTextureFromSurface(
        terminalRenderer, textSurface
    );

    int w, h;
    SDL_QueryTexture(textTexture, NULL, NULL, &w, &h);
    SDL_Rect dst = { (400 - w) / 2, (200 - h) / 2, w, h };

    SDL_RenderCopy(terminalRenderer, textTexture, NULL, &dst);
    SDL_RenderPresent(terminalRenderer);

    SDL_FreeSurface(textSurface);
    SDL_DestroyTexture(textTexture);

    // 3. Wait for input (Y/N)    bool waiting = true;
    bool waiting = true;
    while (waiting) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                exit(0);
            }

            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_y) {
                    liberatedstate = STATE_LIBERATED;
                    waiting = false;

                } else if (event.key.keysym.sym == SDLK_n) {
                    liberatedstate = STATE_PLAYING;
                    waiting = false;
                }
            }
        }

        SDL_Delay(fps);  // Just to keep CPU happy
    }

    // 4. Clean up
    SDL_DestroyRenderer(terminalRenderer);
    SDL_DestroyWindow(terminalWindow);
}


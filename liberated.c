#include "liberated.h"

void liberatedScreen(SDL_Renderer *renderer, TTF_Font *font) {

        // set background colour
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // set text color
        SDL_Color textColor = {0, 100, 100, 255};

        // render text to a surface
        SDL_Surface *textSurface = TTF_RenderText_Solid(font, "LIBERATED!", textColor);

        // convert surface to texture. its all software so its done efficiently
        SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);

        int textW;
        int textH;
        SDL_QueryTexture(textTexture, NULL, NULL, &textW, &textH);

        SDL_Rect textRect = { ((WINDOW_WIDTH -270) / 2), ((WINDOW_HEIGHT - 60) / 2), textW, textH};

        // render the text to the screen so its physically present
        SDL_RenderCopy(renderer, textTexture, NULL, &textRect);
        SDL_RenderPresent(renderer);

        // clean up
        SDL_FreeSurface(textSurface);
        SDL_DestroyTexture(textTexture);
}


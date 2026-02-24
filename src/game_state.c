#include <SDL3/SDL.h>
#include <stdlib.h>
#include <stdio.h>

#include "game_state.h"
#include "game_config.h"

GameState* GameState_Create(void) {
    GameState* state = calloc(1, sizeof(GameState));
    if (!state) {
        return NULL;
    }
    
    state->config = GameConfig_Default();
    
    return state;
}

bool GameState_Init(GameState* state) {
    
    state->window = SDL_CreateWindow(
        state->config.title,
        state->config.win_width,
        state->config.win_height,
        SDL_WINDOW_RESIZABLE
    );
    if (!state->window) {
        return false;
    }

    state->renderer = SDL_CreateRenderer(state->window, NULL);
    if (!state->renderer) {
        return false;
    }

    state->mapViewport = (SDL_FRect){
        .x = 0, 
        .y = 0, 
        .w = (float)state->config.log_width, 
        .h = (float)state->config.log_height
    };

    state->keys = SDL_GetKeyboardState(NULL);
    state->isRunning = true;
    state->playerIdx = -1;
    
    return true;
}

void GameState_Destroy(GameState* state) {
    if (!state) return;

    if (state->renderer) SDL_DestroyRenderer(state->renderer);
    if (state->window) SDL_DestroyWindow(state->window);

    AssetManager_Destroy(&state->assets);

    free(state);
}
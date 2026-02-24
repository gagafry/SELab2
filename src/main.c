#include <SDL3/SDL.h>
#include <stdlib.h>
#include "cglm/cglm.h"
#include "SDL3_image/SDL_image.h"
#include <assert.h>

#include "game_state.h"
#include "game_config.h"


bool CreateAllAnims(GameState *state) {
    if (!AssetManager_CreateAnim(&state->assets, TEX_HERO_IDLE, 10, 1.5)) {
        return false;
    }

    if (!AssetManager_CreateAnim(&state->assets, TEX_HERO_RUN, 16, 1)) {
        return false;
    }

    if (!AssetManager_CreateAnim(&state->assets, TEX_HERO_ATTACK, 7, 1)) {
        return false;
    }

    return true;
}

bool InitializeProgram(GameState* state) {

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        return false;
    }

    if (!GameState_Init(state)) {
        return false;
    }

    if (!AssetManager_LoadAllTextures(&state->assets, state->renderer)) {
        return false;
    }

    if (!CreateAllAnims(state)) {
        return false;
    }

    SDL_SetRenderLogicalPresentation(state->renderer, state->config.log_width, state->config.log_height, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return true;
}

bool Input(GameState *state) {

    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        switch (event.type)
        {
            case SDL_EVENT_QUIT:
                return state->isRunning = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                break;
            case SDL_EVENT_KEY_DOWN:
                break;
            case SDL_EVENT_KEY_UP:
                break;

            default:
                break;
        }
    }

    return true;
}

void PreDraw(GameState* state) {

}

void Draw(GameState* state) {

}

void MainLoop(GameState* state) {

    uint64_t lastCounter = SDL_GetPerformanceCounter();
    uint64_t freq = SDL_GetPerformanceFrequency();

    while (state->isRunning) {

        uint64_t current = SDL_GetPerformanceCounter();
        double deltaTime = (double)(current - lastCounter) / freq;
        lastCounter = current;

        Input(state);

        SDL_SetRenderDrawColor(state->renderer, 25, 0, 25, 255);
        SDL_RenderClear(state->renderer);

        SDL_RenderPresent(state->renderer);
    }

}

int main(int argc, char* argv[]) {
    GameState* state = GameState_Create();
    if (!state) {
        return 1;
    }

    if (!InitializeProgram(state)) {
        GameState_Destroy(state);
        return 1;
    }

    MainLoop(state);

    GameState_Destroy(state);
    SDL_Quit();

    return 0;
}


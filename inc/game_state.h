#ifndef GAME_STATE_H
#define GAME_STATE_H

#include <stdbool.h>
#include <SDL3/SDL.h>
#include "game_config.h"
#include "asset_manager.h"

typedef struct {
    SDL_Texture* texture;
    float scrollFactor;
    float currentPos;
} ParallaxLayer;

typedef struct GameState {
    bool isRunning;
    const bool *keys;
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_FRect mapViewport;

    GameConfig config;

    AssetManager assets;

    int playerIdx;

} GameState;

GameState* GameState_Create(void);
bool GameState_Init(GameState* state);
void GameState_Destroy(GameState* state);

#endif

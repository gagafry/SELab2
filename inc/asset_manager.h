#ifndef ASSET_MANAGER_H
#define ASSET_MANAGER_H

#include <SDL3/SDL.h>
#include "animation.h"

typedef enum {
    TEX_HERO_IDLE,
    TEX_HERO_RUN,
    TEX_HERO_ATTACK,
    TEX_HERO_HURT,
    TEX_TILE_GROUND_MIDDLE,
    TEX_TILE_GROUND_GRASS,
    TEX_BACKGROUND_LAYER_1,
    TEX_BACKGROUND_LAYER_2,
    TEX_BACKGROUND_LAYER_3,
    TEX_TILES,
    TEX_COUNT
} TextureID;

typedef struct AssetManager
{
    SDL_Texture *textures[TEX_COUNT];
    Animation *anims[TEX_COUNT];
} AssetManager;

bool AssetManager_LoadAllTextures(AssetManager* self, SDL_Renderer* ren);
SDL_Texture *AssetManager_LoadTexture(AssetManager* self, SDL_Renderer* ren, TextureID tex_id);

bool AssetManager_CreateAnim(AssetManager* asset_mng, TextureID tex_id, int frameCount, float length);

void AssetManager_Destroy(AssetManager* self);

#endif
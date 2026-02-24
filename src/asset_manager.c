#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <stdlib.h>
#include <stdbool.h>

#include "asset_manager.h"
#include "animation.h"


static const char* TexturePaths[TEX_COUNT] = {
    [TEX_HERO_IDLE]   = "resource/textures/hero/IDLE.png",
    [TEX_HERO_RUN]    = "resource/textures/hero/RUN.png",
    [TEX_HERO_ATTACK] = "resource/textures/hero/ATTACK.png",
    [TEX_HERO_HURT] = "resource/textures/hero/HURT.png",
    [TEX_BACKGROUND_LAYER_1] = "resource/textures/background/background_layer_1.png",
    [TEX_BACKGROUND_LAYER_2] = "resource/textures/background/background_layer_2.png",
    [TEX_BACKGROUND_LAYER_3] = "resource/textures/background/background_layer_3.png",
    [TEX_TILES] = "resource/textures/oak_woods_tileset.png",
};

bool AssetManager_CreateAnim(AssetManager* asset_mng, TextureID tex_id, int frameCount, float length) {
    Animation *anim = Animation_Create(frameCount, length);
    if (!anim) {
        return false;
    }

    asset_mng->anims[tex_id] = anim;
    if (!asset_mng->anims[tex_id]) {
        return false;
    }

    return true;
}

SDL_Texture *AssetManager_LoadTexture(AssetManager* self, SDL_Renderer* ren, TextureID tex_id) {
    if (!self) return false;

    const char* path = TexturePaths[tex_id];

    if (!path) {
        self->textures[tex_id] = NULL;
    }

    self->textures[tex_id] = IMG_LoadTexture(ren, path);
    SDL_SetTextureScaleMode(self->textures[tex_id], SDL_SCALEMODE_NEAREST);

    return self->textures[tex_id];
}

bool AssetManager_LoadAllTextures(AssetManager* self, SDL_Renderer* ren) {
    if (!self) return false;

    for (int i = 0; i < TEX_COUNT; i++) {
        const char* path = TexturePaths[i];

        if (path) {
            self->textures[i] = IMG_LoadTexture(ren, path);
            SDL_SetTextureScaleMode(self->textures[i], SDL_SCALEMODE_NEAREST);

        } else {
            self->textures[i] = NULL;
        }
    }

    return true;
}

void AssetManager_Destroy(AssetManager* self) {
    if (!self) return;

    for (int i = 0; i < TEX_COUNT; i++) {
        if (!self->textures[i]) {
            continue;
        }
        SDL_DestroyTexture(self->textures[i]);

        if (!self->anims[i]) {
            continue;
        }
        Animation_Destroy(self->anims[i]);
    }

}
#ifndef GAME_CONFIG_H
#define GAME_CONFIG_H

#include <stdbool.h>

typedef struct {
    const char* title;

    int win_width;
    int win_height;

    int log_width;
    int log_height;

    int tile_size;
    
    int fps;
    bool fullscreen;
} GameConfig;

GameConfig GameConfig_Default(void);

#endif
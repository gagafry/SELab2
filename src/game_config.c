#include "game_config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GameConfig GameConfig_Default(void) {
    return (GameConfig){
        .title = "endgame",

        .win_width = 800,
        .win_height = 800,

        .log_width = 320 * 2,
        .log_height = 180 * 2,

        .tile_size = 24,

        .fps = 60,
        .fullscreen = false
    };
}


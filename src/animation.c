#include "animation.h"
#include "timer.h"
#include <stdio.h>
#include <stdlib.h>

Animation *Animation_Create(int frameCount, float length) {
    Animation *self = Animation_Alloc();
    if (!self) {
        return NULL;
    }

    if (!Animation_Init(self, frameCount, length)) {
        return NULL;
    }

    return self;
}

Animation *Animation_Alloc() {
    Animation *self = malloc(sizeof(Animation));
    if (!self) {
        return NULL;
    }

    return self;
}

void Animation_Destroy(Animation *self) {
    if (!self) { return; }
    free(self);
}

bool Animation_Init(Animation *self, int frameCount, float length) {
    self->frameCount = frameCount;
    Timer_Init(&self->timer, length, 0);

    return true;
}

float Animation_GetLength(const Timer *timer) { Timer_GetLength(timer); }

int Animation_CurrentFrame(const Animation *anim, const Timer *timer) {
    return (int)(Timer_GetTime(timer) / Timer_GetLength(timer) * anim->frameCount);
}

void Animation_Step(Timer *timer, float deltaTime) { Timer_Step(timer, deltaTime); }
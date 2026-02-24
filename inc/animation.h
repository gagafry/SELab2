#ifndef ANIMATION_H
#define ANIMATION_H

#include "timer.h"

typedef struct Animation
{
    Timer timer;
    int frameCount;
} Animation;

Animation *Animation_Alloc();
Animation *Animation_Create(int frameCount, float length);
bool Animation_Init(Animation *self, int frameCount, float length);
void Animation_Destroy(Animation *self);

float Animation_GetLength(const Timer *timer);
int Animation_CurrentFrame(const Animation *anim, const Timer *timer);
void Animation_Step(Timer *timer, float deltaTime);

#endif
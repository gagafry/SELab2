#ifndef TIMER_H
#define TIMER_H

#include <stdbool.h>

typedef struct Timer
{
    float length, time;
    bool isTimeOut;
} Timer;

void Timer_Init(Timer *self, float length, float time);
void Timer_Step(Timer *self, float deltaTime);

bool Timer_IsTimeOut(const Timer *self);
float Timer_GetTime(const Timer *self);
float Timer_GetLength(const Timer *self);
void Timer_Reset(Timer *self);

#endif
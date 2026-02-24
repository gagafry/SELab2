#include "timer.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void Timer_Init(Timer *self, float length, float time) {
    self->length = length;
    self->time = time;
    self->isTimeOut = false;
}

void Timer_Step(Timer *self, float deltaTime) {
    self->time += deltaTime;

    if (self->time >= self->length) {
        self->time -= self->length;
        self->isTimeOut = true;
    }
}

bool Timer_IsTimeOut(const Timer *self) { return self->isTimeOut; };
float Timer_GetTime(const Timer *self) { return self->time; };
float Timer_GetLength(const Timer *self) { return self->length; };
void Timer_Reset(Timer *self) { self->time = 0; }
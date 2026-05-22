#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>

#define MAX_FRAMES 10
#define MAX_REF 100

typedef struct {
    int hits;
    int misses;
    float hit_rate;
} AlgoResult;

#endif

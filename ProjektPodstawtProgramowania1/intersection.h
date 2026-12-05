#pragma once
#define _CRT_SECURE_NO_WARNINGS

#include "configuration.h"
#include "queue.h"
#include "stats.h"
#include "structures.h"

int maxValue(int firstNumber, int secondNumber);
int generateIntersection(intersection_t* intersection, char screen[HEIGHT][WIDTH]);
int changeLights(intersection_t* intersection, char screen[HEIGHT][WIDTH], direction_t* direction, int beRed);
int updateLights(intersection_t* intersection, char screen[HEIGHT][WIDTH]);
int printIntersection(intersection_t* intersection, char screen[HEIGHT][WIDTH]);
int saveIntersectionMeta(intersection_t* intersection);
int getFirstAxis(intersection_t intersection);


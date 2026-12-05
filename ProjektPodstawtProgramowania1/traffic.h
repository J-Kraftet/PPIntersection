#pragma once
#include <time.h>

#include "configuration.h"
#include "queue.h"
#include "stats.h"
#include "vehicles.h"
#include "loadScenario.h"
#include "intersection.h"

void wait(double number);
int checkKeys(int* automaticMode, int* quitFromSimulation, int isMidStep);
int drawTraffic(direction_t* direction, char screen[HEIGHT][WIDTH], direction_name_t directionName);
int moveTraffic(intersection_t* intersection, direction_name_t directionName, char screen[HEIGHT][WIDTH], statistics_t* statistics);
void clearTraffic(direction_t* direction, char screen[HEIGHT][WIDTH], direction_name_t directionName);
int updateTraffic(intersection_t* intersection, const float seed, char screen[HEIGHT][WIDTH], int step, probabilityForVehicle probability, statistics_t* statistics, int* automaticMode, int* quitFromSimulation, int isSimulationFromFile, FILE* file);


#pragma once

#include <time.h>
#include <stdlib.h>

#include "structures.h"
#include "stats.h"

float generateSeed();
int printMenu();
void setNumberOfLanes(direction_name_t direction, intersection_t* intersection, statistics_t* statistics, int readyNumberEntry, int readyNumberExit);
int setFirstLights(intersection_t* intersection);
int setTimeForLights(int axis, intersection_t* intersection);
void setProbabilityForVehicles(direction_name_t direction, probability_for_vehicle_t* probabilityStruct);
int silumationConfigurator(int isNew, intersection_t* intersection, probability_for_vehicle_t* probability, statistics_t* statistics);
#pragma once


#include "structures.h"
#include <stdlib.h>
#include "queue.h"

int getActualLenghtOfJam(statistics_for_direction_t* dirStats, direction_t direction);
void updateMaxLenghtOfJam(statistics_for_direction_t* dirStats, direction_t direction);
void statsInit(statistics_for_direction_t* dirStats);
int sumStats(direction_t direction, statistics_for_direction_t* dirStats);
int allocateMemoryForStatistics(statistics_for_direction_t* direction, int numberOfLanes);
int getNCarsInJam(statistics_for_direction_t dirStats, direction_t direction);
void updateCurrentStats(statistics_t stats, intersection_t intersection);
int showStats(intersection_t intersection, statistics_t* stats);
int deleteStats(statistics_t* statistics);

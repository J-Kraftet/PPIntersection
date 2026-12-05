#pragma once
#include "queue.h"
#include "stats.h"
#include <time.h>

vehicle_t generateVehicle(const unsigned int seed, int step);
int countLines(const char* filename);
int saveVehiceToFile(vehicle_t vehicle);
direction_name_t generateRandomSpawnDirection(const unsigned int seed, probabilityForVehicle probability);
int setCordsForVehicle(direction_t* direction, int laneNumber, vehicle_t* vehicle, statistics_t* statistics);
int generateNewCarToQueue(intersection_t* intersection, const float seed, int step, probabilityForVehicle probability, statistics_t* statistics);
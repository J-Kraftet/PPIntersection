#pragma once
#define _CRT_SECURE_NO_WARNINGS


#include "configuration.h"
#include "queue.h"
#include "stats.h"
#include "intersection.h"
#include "vehicles.h"
#include "traffic.h"

int loadVehiclesFromFile(intersection_t* intersection, FILE* file, statistics_t* statistics);
int createScenario();
int printLoadScenarioMenu();
int checkCorrectivity(FILE* file);
FILE* loadFileInterface();
int setIntersectionMeta(intersection_t* intersection, FILE* file);
FILE* loadOldConfiguration(intersection_t* intersection, statistics_t* statistics);
FILE* createIntersection(intersection_t* intersection, statistics_t* statistics, char screen[HEIGHT][WIDTH]);
int playSimulation(intersection_t* intersection, statistics_t* statistics);
int loadScenarioFromZero(intersection_t* intersection, statistics_t* statistics);
int loadScenario(intersection_t* intersection, statistics_t* statistics);
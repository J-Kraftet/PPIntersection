#pragma once
#include "structures.h"

void queueInit(queue_t* head);
void addToQueue(queue_t* q, vehicle_t vehicle);
void removeFromQueue(queue_t* q);
int allocateMemoryForQueues(direction_t* direction);
int cleanUpCarsFromQueue(direction_t* direction);
int freeDirectionsQueues(intersection_t* intersection);
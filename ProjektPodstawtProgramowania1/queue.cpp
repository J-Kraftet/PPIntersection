#include <stdlib.h>
#include "queue.h"

// QUEUE
void queueInit(queue_t* head) {
	head->next = NULL;
}

void addToQueue(queue_t* q, vehicle_t vehicle) {
	queue_t* x = (queue_t*)malloc(sizeof(queue_t));
	if (x == NULL) return;

	x->vehicle = vehicle;
	x->next = NULL;

	queue_t* current = q;
	while (current->next != NULL) {
		current = current->next;
	}
	current->next = x;
}

void removeFromQueue(queue_t* q) {
	if (q->next != NULL) {
		void* x = q->next;
		q->next = q->next->next;
		free(x);
	}
}

int allocateMemoryForQueues(direction_t* direction) {
	direction->carsQueue = (queue_t*)calloc(direction->entryLanes, sizeof(queue_t));
	if (direction->carsQueue == NULL) {
		return 0;
	}

	for (int i = 0; i < direction->entryLanes; i++) {
		queueInit(&direction->carsQueue[i]);
	}

	return 1;
}

int cleanUpCarsFromQueue(direction_t* direction) {
	for (int i = 0; i < direction->entryLanes; i++) {
		while (direction->carsQueue[i].next != NULL) {
			removeFromQueue(&direction->carsQueue[i]);
		}
	}
	return 1;
}

int freeDirectionsQueues(intersection_t* intersection) {
	cleanUpCarsFromQueue(&intersection->north);
	cleanUpCarsFromQueue(&intersection->east);
	cleanUpCarsFromQueue(&intersection->south);
	cleanUpCarsFromQueue(&intersection->west);

	free(intersection->north.carsQueue);
	free(intersection->east.carsQueue);
	free(intersection->south.carsQueue);
	free(intersection->west.carsQueue);

	intersection->north.carsQueue = NULL;
	intersection->east.carsQueue = NULL;
	intersection->south.carsQueue = NULL;
	intersection->west.carsQueue = NULL;

	return 1;
}
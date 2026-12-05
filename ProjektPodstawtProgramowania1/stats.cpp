#include "stats.h"
#include "intersection.h"


void statsInit(statistics_for_direction_t* dirStats) {
	dirStats->avgLenghtOfJam = 0;
	dirStats->sumOfVehiclesServiced = 0;
	dirStats->sumOfCarsInJam = 0;
	dirStats->avgTimeOfWaitingSum = 0;
	dirStats->avgTimeOfWaiting = 0;
	dirStats->maxLenghtOfJam = 0;


}

int sumStats(direction_t direction, statistics_for_direction_t* dirStats) {
	int nLanes = direction.entryLanes - 1;
	int nCarsFromDir = 0;
	int nCarsInJam = 0;
	int avgLenghtOfJam = 0;


	for (; nLanes >= 0; nLanes--) {
		nCarsFromDir += dirStats->numberOfVehiclesServiced[nLanes];
		nCarsInJam += dirStats->carsInJam[nLanes];
		avgLenghtOfJam += dirStats->lenghtOfJam[nLanes];
	}
	avgLenghtOfJam = avgLenghtOfJam / direction.entryLanes;

	dirStats->sumOfVehiclesServiced += nCarsFromDir;
	dirStats->sumOfCarsInJam += nCarsInJam;
	dirStats->avgLenghtOfJam = avgLenghtOfJam;
	if (nCarsFromDir != 0) {
		dirStats->avgTimeOfWaiting = dirStats->avgTimeOfWaitingSum / nCarsFromDir;

	}
	else {
		dirStats->avgTimeOfWaiting = 0.0;

	}

	return 1;
}

int allocateMemoryForStatistics(statistics_for_direction_t* direction, int numberOfLanes) {
	direction->carsInJam = (int*)calloc(numberOfLanes, sizeof(int));
	direction->lenghtOfJam = (int*)calloc(numberOfLanes, sizeof(int));
	direction->numberOfVehiclesServiced = (int*)calloc(numberOfLanes, sizeof(int));


	if (direction->carsInJam == NULL || direction->lenghtOfJam == NULL || direction->numberOfVehiclesServiced == NULL) {
		return 0;
	}

	return 1;
}


int getNCarsInJam(statistics_for_direction_t dirStats, direction_t direction) {
	int carsInJamForDirection = 0;
	for (int i = 0; i < direction.entryLanes; i++) {
		carsInJamForDirection += dirStats.carsInJam[i];
	}

	return carsInJamForDirection;
}

void updateCurrentStats(statistics_t stats, intersection_t intersection) {
	int carsInJamNorth = getNCarsInJam(stats.north, intersection.north);
	int carsInJamEast = getNCarsInJam(stats.east, intersection.east);
	int carsInJamSouth = getNCarsInJam(stats.south, intersection.south);
	int carsInJamWest = getNCarsInJam(stats.west, intersection.west);



	mvprintw(HEIGHT + 1, 2, "Number of waiting cars: ");
	mvprintw(HEIGHT + 2, 2, "north lane: %d", carsInJamNorth);
	mvprintw(HEIGHT + 3, 2, "east: %d", carsInJamEast);
	mvprintw(HEIGHT + 4, 2, "south: %d", carsInJamSouth);
	mvprintw(HEIGHT + 5, 2, "west: %d", carsInJamWest);

	refresh();
}

int getActualLenghtOfJam(statistics_for_direction_t* dirStats, direction_t direction) {
	int nLanes = direction.entryLanes - 1;
	int actualLenghtOfJam = 0;

	for (; nLanes >= 0; nLanes--) {
		actualLenghtOfJam = maxValue(dirStats->lenghtOfJam[nLanes], actualLenghtOfJam);
	}

	return actualLenghtOfJam;
}

void updateMaxLenghtOfJam(statistics_for_direction_t* dirStats, direction_t direction) {
	dirStats->maxLenghtOfJam = maxValue(getActualLenghtOfJam(dirStats, direction), dirStats->maxLenghtOfJam);
	
}

int showStats(intersection_t intersection, statistics_t* stats) {
	erase();
	sumStats(intersection.east, &stats->east);
	sumStats(intersection.west, &stats->west);
	sumStats(intersection.south, &stats->south);
	sumStats(intersection.north, &stats->north);

	int carsServicedSum = stats->east.sumOfVehiclesServiced + stats->west.sumOfVehiclesServiced + stats->north.sumOfVehiclesServiced + stats->south.sumOfVehiclesServiced;

	mvprintw(1, 2, "Przejechało aut: ");
	mvprintw(2, 2, "z północnego kierunku: %d", stats->north.sumOfVehiclesServiced);
	mvprintw(3, 2, "ze wschodniego kierunku: %d", stats->east.sumOfVehiclesServiced);
	mvprintw(4, 2, "z południowego kierunku: %d", stats->south.sumOfVehiclesServiced);
	mvprintw(5, 2, "z zachodniego kierunku: %d", stats->west.sumOfVehiclesServiced);
	mvprintw(6, 2, "łącznie: %d", carsServicedSum);
	mvprintw(7, 2, "Długość kolejek aut: (średnia ze wszystkich pasów)");
	mvprintw(8, 2, "z północnego kierunku: %d", stats->north.avgLenghtOfJam);
	mvprintw(9, 2, "ze wschodniego kierunku: %d", stats->east.avgLenghtOfJam);
	mvprintw(10, 2, "z południowego kierunku: %d", stats->south.avgLenghtOfJam);
	mvprintw(11, 2, "z zachodniego kierunku: %d", stats->west.avgLenghtOfJam);
	mvprintw(12, 2, "Maksymalna długość kolejek aut: ");
	mvprintw(13, 2, "z północnego kierunku: %d", stats->north.maxLenghtOfJam);
	mvprintw(14, 2, "ze wschodniego kierunku: %d", stats->east.maxLenghtOfJam);
	mvprintw(15, 2, "z południowego kierunku: %d", stats->south.maxLenghtOfJam);
	mvprintw(16, 2, "z zachodniego kierunku: %d", stats->west.maxLenghtOfJam);
	mvprintw(17, 2, "Średni czas oczekiwania pojazdów: ");
	mvprintw(18, 2, "z północnego kierunku: %d s", stats->north.avgTimeOfWaiting);
	mvprintw(19, 2, "ze wschodniego kierunku: %d s", stats->east.avgTimeOfWaiting);
	mvprintw(20, 2, "z południowego kierunku: %d s", stats->south.avgTimeOfWaiting);
	mvprintw(21, 2, "z zachodniego kierunku: %d s", stats->west.avgTimeOfWaiting);

	// tu reszta
	refresh();
	getch();


	return 1;
}

int deleteStats(statistics_t* statistics) {
	free(statistics->north.numberOfVehiclesServiced);
	free(statistics->north.carsInJam);
	free(statistics->north.lenghtOfJam);
	statistics->north.carsInJam = 0;
	statistics->north.lenghtOfJam = 0;
	statistics->north.numberOfVehiclesServiced = 0;

	free(statistics->east.numberOfVehiclesServiced);
	free(statistics->east.carsInJam);
	free(statistics->east.lenghtOfJam);
	statistics->east.carsInJam = 0;
	statistics->east.lenghtOfJam = 0;
	statistics->east.numberOfVehiclesServiced = 0;

	free(statistics->west.numberOfVehiclesServiced);
	free(statistics->west.carsInJam);
	free(statistics->west.lenghtOfJam);
	statistics->west.carsInJam = 0;
	statistics->west.lenghtOfJam = 0;
	statistics->west.numberOfVehiclesServiced = 0;

	free(statistics->south.numberOfVehiclesServiced);
	free(statistics->south.carsInJam);
	free(statistics->south.lenghtOfJam);
	statistics->south.carsInJam = 0;
	statistics->south.lenghtOfJam = 0;
	statistics->south.numberOfVehiclesServiced = 0;

	return 0;
}

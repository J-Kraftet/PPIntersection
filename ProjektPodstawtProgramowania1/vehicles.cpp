#include "vehicles.h"

vehicle_t generateVehicle(const unsigned int seed, int step) {
	int randomNumber = rand() % NUMBER_OF_VEHICLE_TYPES;
	vehicle_t vehicle;

	switch (randomNumber) {
	case 0:
		vehicle.type = CAR;
		vehicle.identifier = 'C';
		vehicle.lenght = 1;
		vehicle.id = rand();
		vehicle.stepOfSimulationWhenAppeared = step;

		break;
	case 1:
		vehicle = { BUS, 'B', 3, rand(), step };
		break;
	case 2:
		vehicle = { TRUCK, 'T', 4, rand(), step };
		break;
	case 3:
		vehicle = { PRIVILAGED, 'P', 2, rand(), step };
		break;
	default:
		vehicle.type = CAR;
		vehicle.identifier = 'C';
		vehicle.lenght = 1;
		vehicle.id = rand();
		vehicle.stepOfSimulationWhenAppeared = step;

		break;
	}

	return vehicle;

}

int countLines(const char* filename) {
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		return 0;
	}
	int laneNumber = 0;
	int sign;
	while ((sign = fgetc(file)) != EOF) {
		if (sign == '\n') {
			laneNumber++;
		}
	}

	fclose(file);
	return laneNumber;
}

int saveVehiceToFile(vehicle_t vehicle) {
	int lineNumber = countLines("vehicles.txt");
	//if (lineNumber == ) {
	//	mvprintw(HEIGHT - 1, WIDTH - 25, "ERROR! File can't be opened");
	//	refresh();
	//	return 2;
	//}

	FILE* file = fopen("vehicles.txt", "a");
	if (file == NULL) {
		mvprintw(HEIGHT - 1, WIDTH - 25, "ERROR! File can't be opened");
		refresh();
		return 2;
	}

	fprintf(file, "%d: step: %d, type: %d, direction: %d, laneNumber: %d\n", lineNumber, vehicle.stepOfSimulationWhenAppeared, vehicle.type, vehicle.direction_name, vehicle.laneNumber);
	fclose(file);

	return 1;
}

direction_name_t generateRandomSpawnDirection(const unsigned int seed, probabilityForVehicle probability) {
	// THERE ARE ONLY 4 DIRECTIONS
	int probabilitySum = probability.eastEntry + probability.northEntry + probability.westEntry + probability.southEntry;
	int randomNumber = rand() % probabilitySum;

	direction_name_t direction;
	int probabilityIntervals = 0;
	probabilityIntervals += probability.northEntry;
	if (randomNumber < probabilityIntervals) {
		return NORTH;
	}
	probabilityIntervals += probability.eastEntry;

	if (randomNumber < probabilityIntervals) {
		return EAST;
	}

	probabilityIntervals += probability.southEntry;

	if (randomNumber < probabilityIntervals) {
		return SOUTH;
	}

	return WEST;
}


int setCordsForVehicle(direction_t* direction, int laneNumber, vehicle_t* vehicle, statistics_t* statistics) {
	int centrumX = WIDTH / 2, centrumY = HEIGHT / 2;

	switch (direction->name) {
	case NORTH:
		vehicle->x = centrumX - laneNumber * LANE_WIDTH - 1;
		vehicle->y = direction->yCordOfEntry - statistics->north.lenghtOfJam[laneNumber] - 1;

		break;
	case EAST:
		vehicle->x = direction->xCordOfEntry + statistics->east.lenghtOfJam[laneNumber] + 1;
		vehicle->y = centrumY - laneNumber * LANE_WIDTH - 1;


		break;
	case SOUTH:
		vehicle->x = centrumX + laneNumber * LANE_WIDTH + 1;
		vehicle->y = direction->yCordOfEntry + statistics->south.lenghtOfJam[laneNumber] + 1;

		break;
	case WEST:
		vehicle->x = direction->xCordOfEntry - statistics->west.lenghtOfJam[laneNumber] - 1;
		vehicle->y = centrumY + laneNumber * LANE_WIDTH + 1;


		break;
	}

	return 1;
}


int generateNewCarToQueue(intersection_t* intersection, const float seed, int step, probabilityForVehicle probability, statistics_t* statistics) {
	vehicle_t vehicle = generateVehicle(seed, step);
	direction_name_t direction = generateRandomSpawnDirection(seed, probability); //DODAĆ TU PROBABILITY
	
	clock_t timeOfSpawn = clock();
	vehicle.timeOfSpawn = timeOfSpawn;

	switch (direction) {
	case NORTH:
		vehicle.direction_name = NORTH;
		vehicle.laneNumber = rand() % intersection->north.entryLanes;
		setCordsForVehicle(&intersection->north, vehicle.laneNumber, &vehicle, statistics);
		statistics->north.carsInJam[vehicle.laneNumber]++;
		statistics->north.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 1);
		addToQueue(&intersection->north.carsQueue[vehicle.laneNumber], vehicle);

		break;
	case EAST:
		vehicle.direction_name = EAST;
		vehicle.laneNumber = rand() % intersection->east.entryLanes;
		setCordsForVehicle(&intersection->east, vehicle.laneNumber, &vehicle, statistics);
		// TU SIĘ MUSI WYSYPYWAĆ
		statistics->east.carsInJam[vehicle.laneNumber]++;
		statistics->east.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 1);
		addToQueue(&intersection->east.carsQueue[vehicle.laneNumber], vehicle);



		break;
	case SOUTH:
		vehicle.direction_name = SOUTH;
		vehicle.laneNumber = rand() % intersection->south.entryLanes;
		setCordsForVehicle(&intersection->south, vehicle.laneNumber, &vehicle, statistics);
		statistics->south.carsInJam[vehicle.laneNumber]++;
		statistics->south.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 1);
		addToQueue(&intersection->south.carsQueue[vehicle.laneNumber], vehicle);



		break;
	case WEST:
		vehicle.direction_name = WEST;
		vehicle.laneNumber = rand() % intersection->west.entryLanes;
		setCordsForVehicle(&intersection->west, vehicle.laneNumber, &vehicle, statistics);
		statistics->west.carsInJam[vehicle.laneNumber]++;
		statistics->west.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 1);
		addToQueue(&intersection->west.carsQueue[vehicle.laneNumber], vehicle);


		break;
	}

	saveVehiceToFile(vehicle);

	return 1;
}
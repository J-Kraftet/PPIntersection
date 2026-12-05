#include "traffic.h"

void wait(double number) {
	int time = clock();
	while ((clock() - time) < number * CLOCKS_PER_SEC) {
		// NONE
	}
}


int checkKeys(int* automaticMode, int* quitFromSimulation, int isMidStep) {
	if (isMidStep) {
		nodelay(stdscr, TRUE);
		int key;
		while ((key = getch()) != ERR) {
			if (key == 'q' || key == 'Q') {
				*quitFromSimulation = TRUE;
				return 0;
			}
			else if (key == ' ') {
				if (*automaticMode) {
					*automaticMode = FALSE;
					nodelay(stdscr, FALSE);
					int pauseKey;
					do {
						pauseKey = getch();
					} while (pauseKey != KEY_RIGHT && pauseKey != '>' && pauseKey != ' ' && pauseKey != 'q' && pauseKey != 'Q');


					if (pauseKey == ' ') {
						*automaticMode = TRUE;
					}
					else if (pauseKey == 'q' || pauseKey == 'Q') {
						*quitFromSimulation = TRUE;
						return 0;
					}
					else if (pauseKey == KEY_RIGHT || pauseKey == '>') {
						return 2;
					}
				}
				else {
					*automaticMode = TRUE;
				}
				break;
			}
			else if (!(*automaticMode) && (key == KEY_RIGHT || key == '>')) {
				return 2;
			}
		}
		return 1;
	}


	if (!(*automaticMode)) {
		nodelay(stdscr, FALSE);
		int key;
		do {
			key = getch();
		} while (key != KEY_RIGHT && key != '>' && key != ' ' && key != 'q' && key != 'Q');

		if (key == ' ') {
			*automaticMode = TRUE;

		}
		else if (key == 'q' || key == 'Q') {
			*quitFromSimulation = TRUE;
			return 0;
		}
	}

	return 1;
}

int drawTraffic(direction_t* direction, char screen[HEIGHT][WIDTH], direction_name_t directionName) {
	int deltaX = 0, deltaY = 0;

	switch (directionName) {
	case NORTH:
		deltaY = 1;
		break;

	case SOUTH:
		deltaY = -1;
		break;
	case EAST:
		deltaX = -1;
		break;
	case WEST:
		deltaX = 1;
		break;
	default:
		return 2;
	}

	for (int i = 0; i < direction->entryLanes; i++) {
		queue_t* current = direction->carsQueue[i].next;
		while (current != NULL) {
			int lenght = 0;
			while (lenght < current->vehicle.lenght) {
				int x = current->vehicle.x - deltaX * lenght;
				int y = current->vehicle.y - deltaY * lenght;

				if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
					screen[y][x] = current->vehicle.identifier;
				}
				lenght++;
			}
			current = current->next;
		}
	}


	return 1;
}



int moveTraffic(intersection_t* intersection, direction_name_t directionName, char screen[HEIGHT][WIDTH], statistics_t* statistics) {
	//if (quitFromSimulation == FALSE) {
	//	wait(0.1);
	//}
	if (intersection == NULL) return 0;

	int moveStep = 5;
	int dirX = 0, dirY = 0;
	direction_t* direction = NULL;
	direction_t* antagonistDirection = NULL;

	statistics_for_direction_t* directionStatistics = NULL;

	switch (directionName) {
	case NORTH:
		direction = &intersection->north;
		antagonistDirection = &intersection->south;
		if (statistics != NULL) directionStatistics = &statistics->north;
		dirY = 1;
		break;

	case SOUTH:
		direction = &intersection->south;
		antagonistDirection = &intersection->north;
		if (statistics != NULL) directionStatistics = &statistics->south;
		dirY = -1;
		break;

	case EAST:
		direction = &intersection->east;
		antagonistDirection = &intersection->west;
		if (statistics != NULL) directionStatistics = &statistics->east;
		dirX = -1;
		break;

	case WEST:
		direction = &intersection->west;
		antagonistDirection = &intersection->east;
		if (statistics != NULL) directionStatistics = &statistics->west;
		dirX = 1;
		break;

	default:
		return 0;
	}

	if (direction->carsQueue == NULL) return 0;

	for (int i = 0; i < direction->entryLanes; i++) {
		if (i + 1 > antagonistDirection->exitLanes) continue;
		queue_t* current = direction->carsQueue[i].next;

		while (current != NULL) {
			if (direction->trafficLights == RED_LIGHT) {
				int isOnIntersection = 0;
				switch (directionName) {
				case NORTH:
					if (current->vehicle.y >= direction->yCordOfEntry) isOnIntersection = 1;
					break;
				case SOUTH:
					if (current->vehicle.y <= direction->yCordOfEntry) isOnIntersection = 1;
					break;
				case EAST:
					if (current->vehicle.x <= direction->xCordOfEntry) isOnIntersection = 1;
					break;
				case WEST:
					if (current->vehicle.x >= direction->xCordOfEntry) isOnIntersection = 1;
					break;
				}

				if (!isOnIntersection) {
					break;
				}
			}

			for (int len = 0; len < current->vehicle.lenght; len++) {
				int oldX = current->vehicle.x - dirX * len;
				int oldY = current->vehicle.y - dirY * len;

				if (oldX >= 0 && oldX < WIDTH && oldY >= 0 && oldY < HEIGHT) {
					screen[oldY][oldX] = ' ';
				}
			}

			current->vehicle.x += dirX * moveStep;
			current->vehicle.y += dirY * moveStep;

			current = current->next;
		}

		while (direction->carsQueue[i].next != NULL) {
			queue_t* firstVehicle = direction->carsQueue[i].next;
			int rearX = firstVehicle->vehicle.x - dirX * (firstVehicle->vehicle.lenght - 1);
			int rearY = firstVehicle->vehicle.y - dirY * (firstVehicle->vehicle.lenght - 1);

			int outOfBounds = 0;
			if ((dirX > 0 && rearX >= WIDTH) || (dirX < 0 && rearX < 0) ||
				(dirY > 0 && rearY >= HEIGHT) || (dirY < 0 && rearY < 0)) {
				outOfBounds = 1;
			}

			if (!outOfBounds) {
				break;
			}

			if (directionStatistics != NULL) {
				directionStatistics->lenghtOfJam[i] -= (firstVehicle->vehicle.lenght + 1);
				directionStatistics->numberOfVehiclesServiced[i]++;
				clock_t timeOfExit = clock();
				directionStatistics->avgTimeOfWaitingSum += (timeOfExit - firstVehicle->vehicle.timeOfSpawn) / CLOCKS_PER_SEC;

				if (directionStatistics->lenghtOfJam[i] < 0) {
					directionStatistics->lenghtOfJam[i] = 0;

				}
				if (directionStatistics->carsInJam[i] > 0) {
					directionStatistics->carsInJam[i]--;

				}
			}

			removeFromQueue(&direction->carsQueue[i]);
		}
	}

	return 1;
}

void clearTraffic(direction_t* direction, char screen[HEIGHT][WIDTH], direction_name_t directionName) {
	int deltaX = 0, deltaY = 0;

	switch (directionName) {
	case NORTH:
		deltaY = 1;

		break;

	case SOUTH:
		deltaY = -1;
		break;
	case EAST:
		deltaX = -1;
		break;
	case WEST:
		deltaX = 1;
		break;
	default:
		return;
	}

	for (int i = 0; i < direction->entryLanes; i++) {
		queue_t* current = direction->carsQueue[i].next;
		while (current != NULL) {
			for (int lenght = 0; lenght < current->vehicle.lenght; lenght++) {
				int x = current->vehicle.x - deltaX * lenght;
				int y = current->vehicle.y - deltaY * lenght;
				if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
					screen[y][x] = ' ';
				}
			}
			current = current->next;
		}
	}
}



int updateTraffic(intersection_t* intersection, const float seed, char screen[HEIGHT][WIDTH], int step, probabilityForVehicle probability, statistics_t* statistics, int* automaticMode, int* quitFromSimulation, int isSimulationFromFile, FILE* file) {
	if (isSimulationFromFile == FALSE) {
		for (int i = NUMBER_OF_VEHICLES_TO_SPAWN; i > 0; i--) {
			generateNewCarToQueue(intersection, seed, step, probability, statistics);
		}
	}
	else {
		loadVehiclesFromFile(intersection, file, statistics);
	}
	clock_t start = clock();

	updateMaxLenghtOfJam(&statistics->north, intersection->north);
	updateMaxLenghtOfJam(&statistics->east, intersection->east);
	updateMaxLenghtOfJam(&statistics->south, intersection->south);
	updateMaxLenghtOfJam(&statistics->west, intersection->west);




	if (intersection->north.trafficLights == GREEN_LIGHT && intersection->south.trafficLights == GREEN_LIGHT) {
		while ((double)((clock() - start)) / CLOCKS_PER_SEC < intersection->north.timeForGreenLight && !(*quitFromSimulation)) {
			if (intersection->step != 0) {
				moveTraffic(intersection, NORTH, screen, statistics);
				moveTraffic(intersection, SOUTH, screen, statistics);
				moveTraffic(intersection, EAST, screen, statistics);
				moveTraffic(intersection, WEST, screen, statistics);

				clearTraffic(&intersection->north, screen, NORTH);
				clearTraffic(&intersection->south, screen, SOUTH);

			}
			drawTraffic(&intersection->north, screen, NORTH);
			drawTraffic(&intersection->south, screen, SOUTH);
			drawTraffic(&intersection->east, screen, EAST);
			drawTraffic(&intersection->west, screen, WEST);

			printIntersection(intersection, screen);
			updateCurrentStats(*statistics, *intersection);

			refresh();

			//if (*automaticMode) {
			wait(0.2);
			//}

			clock_t pauseStart = clock();
			int keyStatus = checkKeys(automaticMode, quitFromSimulation, 1);
			start += (clock() - pauseStart);

			if (keyStatus == 0 || *quitFromSimulation) {
				return 0;
			}
			if (keyStatus == 2) {
				return 2;
			}
		}
	}
	else if (intersection->east.trafficLights == GREEN_LIGHT && intersection->west.trafficLights == GREEN_LIGHT) {
		while ((double)(clock() - start) / CLOCKS_PER_SEC < intersection->west.timeForGreenLight && !(*quitFromSimulation)) {
			if (intersection->step != 0) {
				moveTraffic(intersection, EAST, screen, statistics);
				moveTraffic(intersection, WEST, screen, statistics);
				moveTraffic(intersection, NORTH, screen, statistics);
				moveTraffic(intersection, SOUTH, screen, statistics);

				clearTraffic(&intersection->east, screen, EAST);
				clearTraffic(&intersection->west, screen, WEST);

			}

			drawTraffic(&intersection->north, screen, NORTH);
			drawTraffic(&intersection->south, screen, SOUTH);
			drawTraffic(&intersection->east, screen, EAST);
			drawTraffic(&intersection->west, screen, WEST);



			printIntersection(intersection, screen);
			updateCurrentStats(*statistics, *intersection);

			refresh();

			//if (*automaticMode) {
			wait(0.2);
			//}

			clock_t pauseStart = clock();
			int keyStatus = checkKeys(automaticMode, quitFromSimulation, 1);
			start += (clock() - pauseStart);

			if (keyStatus == 0 || *quitFromSimulation) {
				return 0;
			}
			if (keyStatus == 2) {
				return 2;
			}
		}
	}

	return 1;
}
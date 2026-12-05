#include "loadScenario.h"

int loadVehiclesFromFile(intersection_t* intersection, FILE* file, statistics_t* statistics) {
	vehicle_t vehicle;
	int lineCount;
	while (fscanf(file, "%d: step: %d, type: %d, direction: %d, laneNumber: %d", &lineCount, &vehicle.stepOfSimulationWhenAppeared, &vehicle.type, &vehicle.direction_name, &vehicle.laneNumber) == 5) {
		if (vehicle.stepOfSimulationWhenAppeared == intersection->step) {
			switch (vehicle.type) {
			case CAR:
				vehicle.identifier = 'C';
				vehicle.lenght = 1;

				break;
			case BUS:
				vehicle.identifier = 'B';
				vehicle.lenght = 3;

				break;

			case TRUCK:
				vehicle.identifier = 'T';
				vehicle.lenght = 4;
				break;
			case PRIVILAGED:
				vehicle.identifier = 'P';
				vehicle.lenght = 2;
				break;
			}

			switch (vehicle.direction_name) {
			case NORTH:
				setCordsForVehicle(&intersection->north, vehicle.laneNumber, &vehicle, statistics);
				statistics->north.carsInJam[vehicle.laneNumber]++;
				statistics->north.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 1);
				addToQueue(&intersection->north.carsQueue[vehicle.laneNumber], vehicle);

				break;
			case EAST:
				setCordsForVehicle(&intersection->east, vehicle.laneNumber, &vehicle, statistics);
				statistics->east.carsInJam[vehicle.laneNumber]++;
				statistics->east.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 1);
				addToQueue(&intersection->east.carsQueue[vehicle.laneNumber], vehicle);

				break;
			case SOUTH:
				setCordsForVehicle(&intersection->south, vehicle.laneNumber, &vehicle, statistics);
				statistics->south.carsInJam[vehicle.laneNumber]++;
				statistics->south.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 1);
				addToQueue(&intersection->south.carsQueue[vehicle.laneNumber], vehicle);

				break;
			case WEST:
				setCordsForVehicle(&intersection->west, vehicle.laneNumber, &vehicle, statistics);
				statistics->west.carsInJam[vehicle.laneNumber]++;
				statistics->west.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 1);
				addToQueue(&intersection->west.carsQueue[vehicle.laneNumber], vehicle);

				break;
			}

		}
		else if (vehicle.stepOfSimulationWhenAppeared > intersection->step) {
			break;
		}
		else {
			return 2;
		}
	}
}

int createScenario() {
	return 0;
}


int printLoadScenarioMenu() {
	const char* options[3] = {
	"1. Load simulation from file and play from zero", "2. Load simulation from file and play from the stop moment", "3. Quit"
	};
	int selected = 1;
	int key = 0;

	while (key != '\n' && key != KEY_ENTER && key != '\r') {
		erase();
		mvprintw(1, 2, "=== INTERSECTION SIMULATION ===");

		for (int i = 0; i < NUMBER_OF_OPTIONS; i++) {
			int optionNumber = i + 1;
			if (optionNumber == selected) {
				attron(A_REVERSE);
				mvprintw(4 + i, 4, "-> %s", options[i]);
				attroff(A_REVERSE);
			}
			else {
				mvprintw(4 + i, 4, "   %s", options[i]);
			}
		}
		refresh();
		key = getch();

		if (key == KEY_UP) {
			selected--;
			if (selected < 1) {
				selected = 3;
			}
		}
		else if (key == KEY_DOWN) {
			selected++;
			if (selected > 3) {
				selected = 1;
			}
		}
	}
	return selected;
}

int checkCorrectivity(FILE* file) {
	int lanes[8], timeForGreen[2], timeForRed[2], axis;

	int number, step, type, direction, laneNumber, maxLanes[4] = { 0 };
	// tutaj srpawdzić czy mamy 1: step: 0, type: 3, direction: 2, laneNumber: 0

	while (fscanf(file, "%d: step: %d, type: %d, direction: %d, laneNumber: %d", &number, &step, &type, &direction, &laneNumber) == 5) {

		if (number < 0) return FALSE;
		if (step < 0) return FALSE;
		if (type < 0 || type >= NUMBER_OF_VEHICLE_TYPES) return FALSE;
		// mogą być tylkko 4 directions
		if (direction < 0 || direction > 3) return FALSE;
		if (laneNumber < 0 || laneNumber > LIMIT_OF_LANES) return FALSE;

		if (laneNumber > maxLanes[direction]) {
			maxLanes[direction] = laneNumber;
		}
	}



	if (fscanf(file, "north: entry: %d exit: %d, east: entry: %d exit: %d, south: entry: %d exit: %d, west: entry: %d exit: %d, north-south: timeForGreen: %d, timeForRed: %d, west-east: timeForGreen: %d timeForRed: %d, firstAxis: %d",
		&lanes[0], &lanes[1], &lanes[2], &lanes[3], &lanes[4], &lanes[5], &lanes[6], &lanes[7],
		&timeForGreen[0], &timeForRed[0], &timeForGreen[1], &timeForRed[1], &axis) != 13) {

		return FALSE;
	}
	for (int i = 0; i < 8; i++) {
		if (lanes[i] < 1 || lanes[i] > LIMIT_OF_LANES) {
			return FALSE;
		}
	}

	//entry lanes to lanes0 2 4 6
	for (int i = 0; i < 4; i++) {
		if (maxLanes[i] >= lanes[i * 2]) {
			return FALSE;
		}
	}

	for (int i = 0; i < 2; i++) {
		if (timeForGreen[i] <= 0 || timeForGreen[i] > 120) {
			return FALSE;
		}
		else if (timeForRed[i] <= 0 || timeForRed[i] > 120) {
			return FALSE;
		}
	}

	if (timeForGreen[0] != timeForRed[1] || timeForGreen[1] != timeForRed[0]) {
		return FALSE;
	}
	else if (axis != NORTH + SOUTH && axis != EAST + WEST) {
		return FALSE;
	}

	rewind(file);
	return TRUE;
}

FILE* loadFileInterface() {
	nodelay(stdscr, FALSE);
	echo();

	int isInputCorrect = FALSE;
	//FILE* file = NULL;
	char filename[100];
	while (!isInputCorrect) {
		erase();
		curs_set(1);

		mvprintw(1, 2, "Enter the name of file with scenario");
		refresh();

		mvscanw(2, 2, "%99s", filename);
		FILE* file = fopen(filename, "rb");
		if (file == NULL) {
			mvprintw(3, 2, "File don't exist or cannot be opened");
			refresh();
			getch();
		}
		else if (checkCorrectivity(file) == FALSE) {
			mvprintw(3, 2, "File contains invalid of sequence of words");
			refresh();
			getch();
		}
		else {
			// rewind(file) ???
			noecho();
			curs_set(0);
			return file;
		}

	}
}

int setIntersectionMeta(intersection_t* intersection, FILE* file) {
	intersection->north.name = NORTH;
	intersection->east.name = EAST;
	intersection->south.name = SOUTH;
	intersection->west.name = WEST;

	//tych danych nie wykorzystujemy
	int number, step, type, direction, laneNumber;
	while (fscanf(file, " %d: step: %d, type: %d, direction: %d, laneNumber: %d", &number, &step, &type, &direction, &laneNumber) == 5) {
		//NIC
		//przewijamy na koniec linijek ze wczytywaniem aut
	}

	int axis;
	if (fscanf(file, "north: entry: %d exit: %d, east: entry: %d exit: %d, south: entry: %d exit: %d, west: entry: %d exit: %d, north-south: timeForGreen: %d, timeForRed: %d, west-east: timeForGreen: %d timeForRed: %d, firstAxis: %d",
		&intersection->north.entryLanes, &intersection->north.exitLanes, &intersection->east.entryLanes, &intersection->east.exitLanes,
		&intersection->south.entryLanes, &intersection->south.exitLanes, &intersection->west.entryLanes, &intersection->west.exitLanes,
		&intersection->north.timeForGreenLight, &intersection->north.timeForRedLight, &intersection->west.timeForGreenLight, &intersection->west.timeForRedLight, &axis) != 13) {
		return 2;
	}

	intersection->south.timeForGreenLight = intersection->north.timeForGreenLight;
	intersection->south.timeForRedLight = intersection->north.timeForRedLight;
	intersection->east.timeForGreenLight = intersection->west.timeForGreenLight;
	intersection->east.timeForRedLight = intersection->west.timeForRedLight;

	switch (axis) {
	case NORTH + SOUTH:

		intersection->north.trafficLights = GREEN_LIGHT;
		intersection->south.trafficLights = GREEN_LIGHT;
		intersection->east.trafficLights = RED_LIGHT;
		intersection->west.trafficLights = RED_LIGHT;

		break;
	case WEST + EAST:
		intersection->north.trafficLights = RED_LIGHT;
		intersection->south.trafficLights = RED_LIGHT;
		intersection->east.trafficLights = GREEN_LIGHT;
		intersection->west.trafficLights = GREEN_LIGHT;

		break;
	}

	rewind(file);
	return 0;
}



FILE* loadOldConfiguration(intersection_t* intersection, statistics_t* statistics) {
	FILE* file = loadFileInterface();
	statsInit(&statistics->north);
	statsInit(&statistics->east);
	statsInit(&statistics->south);
	statsInit(&statistics->west);

	setIntersectionMeta(intersection, file);

	setNumberOfLanes(NORTH, intersection, statistics, intersection->north.entryLanes, intersection->north.exitLanes);
	setNumberOfLanes(EAST, intersection, statistics, intersection->east.entryLanes, intersection->east.exitLanes);
	setNumberOfLanes(SOUTH, intersection, statistics, intersection->south.entryLanes, intersection->south.exitLanes);
	setNumberOfLanes(WEST, intersection, statistics, intersection->west.entryLanes, intersection->west.exitLanes);

	return file;
}

FILE* createIntersection(intersection_t* intersection, statistics_t* statistics, char screen[HEIGHT][WIDTH]) {
	intersection->step = 0;
	FILE* file = loadOldConfiguration(intersection, statistics);

	// trzeba sprawdzić jak jest zbudowane intersection
	//silumationConfigurator(YES, &intersection, &probability, &statistics);

	generateIntersection(intersection, screen);
	printIntersection(intersection, screen);
	updateCurrentStats(*statistics, *intersection);


	return file;

}


int playSimulation(intersection_t* intersection, statistics_t* statistics) {
	char screen[HEIGHT][WIDTH];
	FILE* file = createIntersection(intersection, statistics, screen);

	int quit = FALSE;
	while (!quit) {
		updateCurrentStats(*statistics, *intersection);

		printIntersection(intersection, screen);
		updateCurrentStats(*statistics, *intersection);

		nodelay(stdscr, TRUE);
		int quitFromSimulation = FALSE;
		int automaticMode = FALSE;
		const unsigned int seed = generateSeed();
		probability_for_vehicle_t probability = { 0 };
		srand(seed);
		while (!quitFromSimulation) {
			updateLights(intersection, screen);
			int stepStatus = updateTraffic(intersection, seed, screen, intersection->step, probability, statistics, &automaticMode, &quitFromSimulation, TRUE, file);
			intersection->step++;

			if (quitFromSimulation || stepStatus == 0) {
				break;
			}

			if (stepStatus != 2 && !automaticMode) {
				checkKeys(&automaticMode, &quitFromSimulation, 0);
			}
		}
		nodelay(stdscr, FALSE);


		if (quitFromSimulation == TRUE) {
			saveIntersectionMeta(intersection);
			showStats(*intersection, statistics); //przetestuj to
			deleteStats(statistics);
			freeDirectionsQueues(intersection);

			getch();
			quit = TRUE;

		}
	}

	if (file != NULL) {
		fclose(file);
	}

	// trzeba sprawdzić długośc pliku i odtwarzać tak długo jak dlugi jest plik
	//while () // tak dlugo jak vehicles.txt nie jest puste i ostatni pojazd nie przejedzie to play simulation
	return 1;
}

int loadScenarioFromZero(intersection_t* intersection, statistics_t* statistics) {
	playSimulation(intersection, statistics);

	return 1;
}

int loadScenario(intersection_t* intersection, statistics_t* statistics) {
	int option = printLoadScenarioMenu();
	if (option == QUIT) {
		return 3;
	}
	else if (option == LOAD_FROM_ZERO) {
		playSimulation(intersection, statistics);

	}
	else if (option == LOAD_LAST_MOMENT) {
		//loadScenarioLastMoment();
	}

}
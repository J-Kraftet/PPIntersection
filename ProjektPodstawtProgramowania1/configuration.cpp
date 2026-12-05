#include "configuration.h"

float generateSeed() {
	srand(time(NULL));
	const float seed = rand();
	return seed;
}

int printMenu() {
	const char* options[3] = {
		"1. Create new simulation", "2. Load simulation", "3. Quit"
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

void setNumberOfLanes(direction_name_t direction, intersection_t* intersection, statistics_t* statistics, int readyNumberEntry, int readyNumberExit) {
	int entryLanes, exitLanes, correctValue;
	const char* directionNames[] = { "north", "east", "south", "west" };
	correctValue = NO;


	echo();
	curs_set(1);

	while (correctValue != YES) {
		int isInputCorrect;
		if (readyNumberEntry == NULL) {
			erase();
			mvprintw(3, 2, "Enter the number of traffic lanes leading from the %s direction\n", directionNames[direction]);
			refresh();
			isInputCorrect = mvscanw(4, 2, "%d", &entryLanes);
			if (isInputCorrect != YES) continue;
		}
		else if (readyNumberEntry > 0) {
			isInputCorrect = YES;
			entryLanes = readyNumberEntry;
		}
		else break;


		if (isInputCorrect == YES && (1 <= entryLanes) && (LIMIT_OF_LANES >= entryLanes)) {
			switch (direction) {
			case NORTH:
				intersection->north.entryLanes = entryLanes;
				allocateMemoryForQueues(&intersection->north);
				allocateMemoryForStatistics(&statistics->north, entryLanes);

				correctValue = YES;
				break;
			case EAST:
				intersection->east.entryLanes = entryLanes;
				allocateMemoryForQueues(&intersection->east);
				allocateMemoryForStatistics(&statistics->east, entryLanes);


				correctValue = YES;

				break;
			case SOUTH:
				intersection->south.entryLanes = entryLanes;
				allocateMemoryForQueues(&intersection->south);
				allocateMemoryForStatistics(&statistics->south, entryLanes);


				correctValue = YES;

				break;
			case WEST:
				intersection->west.entryLanes = entryLanes;
				allocateMemoryForQueues(&intersection->west);
				allocateMemoryForStatistics(&statistics->west, entryLanes);


				correctValue = YES;

				break;
			}
		}
		else {
			mvprintw(6, 2, "Invalid value");
			refresh();
			noecho();
			getch();
			echo();
		}
	}


	correctValue = NO;
	while (correctValue != YES) {
		int isInputCorrect;
		if (readyNumberExit == NULL) {
			erase();
			mvprintw(3, 2, "Enter the number of traffic lanes exiting the intersection from the %s direction\n", directionNames[direction]);
			refresh();
			isInputCorrect = mvscanw(4, 2, "%d", &exitLanes);
		}
		else if (readyNumberExit > 0) {
			isInputCorrect = YES;
			exitLanes = readyNumberExit;
		}
		else break;

		if (isInputCorrect == YES && (1 <= exitLanes) && (LIMIT_OF_LANES >= exitLanes)) {
			switch (direction) {
			case NORTH:
				intersection->north.exitLanes = exitLanes;

				break;
			case EAST:
				intersection->east.exitLanes = exitLanes;

				break;
			case SOUTH:
				intersection->south.exitLanes = exitLanes;

				break;
			case WEST:
				intersection->west.exitLanes = exitLanes;

				break;
			}
			correctValue = YES;
		}
		else {
			mvprintw(6, 2, "Invalid value");
			refresh();
			noecho();
			getch();
			echo();
		}
	}
	noecho();
	curs_set(0);
}

int setFirstLights(intersection_t* intersection) {
	int selected = 0;
	int ch = 0;

	nodelay(stdscr, FALSE);
	keypad(stdscr, TRUE);

	erase();
	mvprintw(1, 2, "Set which ligts should be green at the start of the simulation");
	// TU PRZYCISK NORTH-SOUTH I WEST-EAST

	while (ch != '\n' && ch != '\r' && ch != KEY_ENTER) {
		if (selected == 0) attron(A_REVERSE);

		mvprintw(3, 4, "[ NORTH - SOUTH ]");
		attroff(A_REVERSE);

		if (selected == 1) attron(A_REVERSE);

		mvprintw(5, 4, "[ WEST - EAST ]");
		attroff(A_REVERSE);
		refresh();

		ch = getch();
		if (ch == KEY_UP || ch == KEY_DOWN) {
			selected = !selected;
		}
	}

	if (selected == 0) {
		intersection->north.trafficLights = RED_LIGHT;
		intersection->south.trafficLights = RED_LIGHT;
		intersection->east.trafficLights = GREEN_LIGHT;
		intersection->west.trafficLights = GREEN_LIGHT;
	}
	else if (selected == 1) {
		intersection->north.trafficLights = GREEN_LIGHT;
		intersection->south.trafficLights = GREEN_LIGHT;
		intersection->east.trafficLights = RED_LIGHT;
		intersection->west.trafficLights = RED_LIGHT;
	}

	return 1;
}

int setTimeForLights(int axis, intersection_t* intersection) {
	curs_set(1);
	nodelay(stdscr, FALSE);
	echo();

	int isInputCorrect = FALSE;
	unsigned int time = 0;
	while (!isInputCorrect) {
		time = 0;
		erase();
		if (axis == NORTH + SOUTH) {
			mvprintw(1, 2, "Set time for green lights for north-south axis");


		}
		else if (axis == WEST + EAST) {
			mvprintw(1, 2, "Set time for green lights for west-east axis");
		}
		else {
			noecho();
			curs_set(0);
			return 0;
		}

		refresh();

		mvscanw(2, 2, "%u", &time);
		if (time > 0 && time < 120) {
			isInputCorrect = TRUE;
			break;
		}
		else {
			mvprintw(3, 2, "Invalid input");
			refresh();
			getch();
		}
	}


	switch (axis) {
	case NORTH + SOUTH:
		intersection->north.timeForGreenLight = time;
		intersection->south.timeForGreenLight = time;
		if (intersection->west.timeForGreenLight != NULL) {
			intersection->north.timeForRedLight = intersection->west.timeForGreenLight;
			intersection->south.timeForRedLight = intersection->west.timeForGreenLight;
			intersection->west.timeForRedLight = intersection->north.timeForGreenLight;
			intersection->east.timeForRedLight = intersection->north.timeForGreenLight;
		}
		break;
	case EAST + WEST:
		intersection->west.timeForGreenLight = time;
		intersection->east.timeForGreenLight = time;
		if (intersection->north.timeForGreenLight != NULL) {
			intersection->west.timeForRedLight = intersection->north.timeForGreenLight;
			intersection->east.timeForRedLight = intersection->north.timeForGreenLight;
			intersection->north.timeForRedLight = intersection->west.timeForGreenLight;
			intersection->south.timeForRedLight = intersection->west.timeForGreenLight;
		}
		break;
	}

	noecho();
	curs_set(0);


	return 1;
}


// PROBABILITY
void setProbabilityForVehicles(direction_name_t direction, probability_for_vehicle_t* probabilityStruct) {
	int probabilityForDirection, correctValue;
	const char* directionNames[] = { "north", "east", "south", "west" };
	correctValue = NO;

	echo();
	curs_set(0);
	int cumulativeProbability = probabilityStruct->eastEntry + probabilityStruct->northEntry + probabilityStruct->southEntry + probabilityStruct->westEntry;

	while (correctValue != YES) {
		erase();
		mvprintw(3, 1, "Enter the probability of car incoming from the %s direction\n", directionNames[direction]);
		refresh();
		if (mvscanw(4, 2, "%d", &probabilityForDirection) > 0) {
			if ((100 < probabilityForDirection) || (0 >= probabilityForDirection)) continue;
			if (probabilityForDirection > (100 - cumulativeProbability)) continue;
			else {
				switch (direction) {
				case NORTH:
					probabilityStruct->northEntry = probabilityForDirection;
					correctValue = YES;
					break;
				case EAST:
					probabilityStruct->eastEntry = probabilityForDirection;
					correctValue = YES;

					break;
				case SOUTH:
					probabilityStruct->southEntry = probabilityForDirection;
					correctValue = YES;

					break;
				case WEST:
					probabilityStruct->westEntry = probabilityForDirection;
					correctValue = YES;

					break;
				}
			}
		}
		else {
			mvprintw(6, 2, "Invalid value");
			refresh();
			noecho();
			getch();
			echo();
		}
	}
	noecho();
	curs_set(0);
}

int silumationConfigurator(int isNew, intersection_t* intersection, probability_for_vehicle_t* probability, statistics_t* statistics) {
	intersection->north.name = NORTH;
	intersection->east.name = EAST;
	intersection->south.name = SOUTH;
	intersection->west.name = WEST;

	statsInit(&statistics->north);
	statsInit(&statistics->east);
	statsInit(&statistics->south);
	statsInit(&statistics->west);


	if (isNew == YES) {
		setNumberOfLanes(NORTH, intersection, statistics, NULL, NULL);
		setNumberOfLanes(EAST, intersection, statistics, NULL, NULL);
		setNumberOfLanes(SOUTH, intersection, statistics, NULL, NULL);
		setNumberOfLanes(WEST, intersection, statistics, NULL, NULL);
		setProbabilityForVehicles(NORTH, probability);
		setProbabilityForVehicles(EAST, probability);
		setProbabilityForVehicles(SOUTH, probability);
		setProbabilityForVehicles(WEST, probability);
		setTimeForLights(NORTH + SOUTH, intersection);
		setTimeForLights(EAST + WEST, intersection);
		setFirstLights(intersection);
		return 1;
	}

	return 0;
}
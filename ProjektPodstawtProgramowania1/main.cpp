#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <curses.h>

#define YES 1
#define NO 0

#define WIDTH 100
#define HEIGHT 40
#define NUMBER_OF_VEHICLES_TO_SPAWN 20
#define MOVE_DISTANCE -5

#define LIMIT_OF_LANES 5
#define LANE_WIDTH 2

#define VEHICLES_PER_SECOND 0.5
#define NUMBER_OF_OPTIONS 3

// CAR, BUS, TRUCK, PRIVILAGED
#define NUMBER_OF_VEHICLE_TYPES 4

//ENUMS

typedef enum {
	LOAD_FROM_ZERO = 1, LOAD_LAST_MOMENT = 2, QUIT = 3
} load_options_names_t;

typedef enum {
	NORTH, EAST, SOUTH, WEST
} direction_name_t;

typedef enum {
	RED_LIGHT, YELLOW_LIGHT, GREEN_LIGHT
} lights_color_t;

typedef enum {
	CAR, BUS, TRUCK, PRIVILAGED
} vehicle_name_t;

// STRUCTURES

typedef struct vehicle {
	unsigned char type;
	char identifier;
	unsigned char lenght;
	int id;
	int stepOfSimulationWhenAppeared;
	direction_name_t direction_name;
	unsigned int x;
	unsigned int y;
	int distanceFromLights;
	unsigned int laneNumber;
} vehicle_t;

typedef struct queue {
	vehicle_t vehicle;
	struct queue* next;
} queue_t;

typedef struct {
	int x;
	int y;
} traffic_ligts_placeholder_t;

typedef struct {
	direction_name_t name;
	int entryLanes;
	int exitLanes;
	int trafficLights;
	int timeForGreenLight;
	int timeForRedLight;
	traffic_ligts_placeholder_t trafficLightsPlaceholder;
	union {
		struct {
			int xCordOfEntry;
			int maxYCordOfEntry;
			int minYCordOfEntry;
		};
		struct {
			int yCordOfEntry;
			int maxXCordOfEntry;
			int minXCordOfEntry;
		};
	};
	int distanceFromEntry;
	queue_t* carsQueue;
} direction_t;

typedef struct {
	direction_t north;
	direction_t east;
	direction_t south;
	direction_t west;
	int step;
} intersection_t;

typedef struct probabilityForVehicle {
	char northEntry;
	char eastEntry;
	char southEntry;
	char westEntry;
} probability_for_vehicle_t;

typedef struct {
	direction_name_t name;
	int* numberOfVehiclesServiced;
	int* lenghtOfJam;
	int* carsInJam;
	int sumOfVehiclesServiced;
	int avgLenghtOfJam;
	int sumOfCarsInJam;

} statistics_for_direction_t;

typedef struct {
	statistics_for_direction_t north;
	statistics_for_direction_t east;
	statistics_for_direction_t south;
	statistics_for_direction_t west;
} statistics_t;




int printMenu();
void createNewSimulation();
int silumationConfigurator(int isNew, intersection_t* intersection, probability_for_vehicle_t* probability, statistics_t* statistics);
void setNumberOfLanes(direction_name_t direction, intersection_t* intersection, statistics_t* statistics, int readyNumberEntry, int readyNumberExit);
void setProbabilityForVehicles(direction_name_t direction, probability_for_vehicle_t* probabilityStruct);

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

//MENU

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

//Interfejs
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
	case NORTH+SOUTH:
		intersection->north.timeForGreenLight = time;
		intersection->south.timeForGreenLight = time;
		if (intersection->west.timeForGreenLight != NULL) {
			intersection->north.timeForRedLight = intersection->west.timeForGreenLight;
			intersection->south.timeForRedLight = intersection->west.timeForGreenLight;
			intersection->west.timeForRedLight = intersection->north.timeForGreenLight;
			intersection->east.timeForRedLight = intersection->north.timeForGreenLight;
		}
		break;
	case EAST+WEST:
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

void statsInit(statistics_for_direction_t* dirStats) {
	dirStats->avgLenghtOfJam = 0;
	dirStats->sumOfVehiclesServiced = 0;
	dirStats->sumOfCarsInJam = 0;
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


int silumationConfigurator(int isNew, intersection_t *intersection, probability_for_vehicle_t* probability, statistics_t* statistics) {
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
		setTimeForLights(EAST+WEST,  intersection);
		setFirstLights(intersection);
		return 1;
	}

	return 0;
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

int allocateMemoryForStatistics(statistics_for_direction_t* direction, int numberOfLanes) {
	direction->carsInJam = (int*)calloc(numberOfLanes, sizeof(int));
	direction->lenghtOfJam = (int*)calloc(numberOfLanes, sizeof(int));
	direction->numberOfVehiclesServiced = (int*)calloc(numberOfLanes, sizeof(int));


	if (direction->carsInJam == NULL || direction->lenghtOfJam == NULL || direction->numberOfVehiclesServiced == NULL) {
		return 0;
	}

	return 1;
}

void setNumberOfLanes(direction_name_t direction, intersection_t *intersection, statistics_t* statistics, int readyNumberEntry, int readyNumberExit) {
	int entryLanes, exitLanes, correctValue;
	const char *directionNames[] = { "north", "east", "south", "west" };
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
		} else {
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

// INTERSECTION

int maxValue(int firstNumber, int secondNumber) {
	if (firstNumber >= secondNumber) {
		return firstNumber;
	}
	else {
		return secondNumber;
	}
}

int generateIntersection(intersection_t* intersection, char screen[HEIGHT][WIDTH]) {
	int centrumX = WIDTH / 2;
	int centrumY = HEIGHT / 2;


	intersection->west.xCordOfEntry = centrumX - maxValue(intersection->north.entryLanes, intersection->south.exitLanes) * LANE_WIDTH;
	intersection->east.xCordOfEntry = centrumX + maxValue(intersection->south.entryLanes, intersection->north.exitLanes) * LANE_WIDTH;
	intersection->north.yCordOfEntry = centrumY - maxValue(intersection->east.entryLanes, intersection->west.exitLanes) * LANE_WIDTH;
	intersection->south.yCordOfEntry = centrumY + maxValue(intersection->west.entryLanes, intersection->east.exitLanes) * LANE_WIDTH;

	intersection->west.maxYCordOfEntry = centrumY - intersection->west.exitLanes * LANE_WIDTH;
	intersection->east.maxYCordOfEntry = centrumY - intersection->east.entryLanes * LANE_WIDTH;
	intersection->west.minYCordOfEntry = centrumY + intersection->west.entryLanes * LANE_WIDTH;
	intersection->east.minYCordOfEntry = centrumY + intersection->east.exitLanes * LANE_WIDTH;
	intersection->north.maxXCordOfEntry = centrumX + intersection->north.exitLanes * LANE_WIDTH;
	intersection->south.maxXCordOfEntry = centrumX + intersection->south.entryLanes * LANE_WIDTH;
	intersection->north.minXCordOfEntry = centrumX - intersection->north.entryLanes * LANE_WIDTH;
	intersection->south.minXCordOfEntry = centrumX - intersection->south.exitLanes * LANE_WIDTH;

	intersection->north.distanceFromEntry = intersection->north.yCordOfEntry;
	intersection->south.distanceFromEntry = HEIGHT - intersection->south.yCordOfEntry;
	intersection->west.distanceFromEntry = intersection->west.xCordOfEntry;
	intersection->east.distanceFromEntry = WIDTH - intersection->east.xCordOfEntry;

	intersection->north.trafficLightsPlaceholder.x = centrumX - intersection->north.entryLanes * LANE_WIDTH - 1;
	intersection->north.trafficLightsPlaceholder.y = intersection->north.yCordOfEntry - 1;
	intersection->east.trafficLightsPlaceholder.x = intersection->east.xCordOfEntry +1;
	intersection->east.trafficLightsPlaceholder.y = centrumY - intersection->east.entryLanes * LANE_WIDTH - 1;
	intersection->south.trafficLightsPlaceholder.x = centrumX + intersection->south.entryLanes * LANE_WIDTH + 1;
	intersection->south.trafficLightsPlaceholder.y = intersection->south.yCordOfEntry + 1;
	intersection->west.trafficLightsPlaceholder.x = intersection->west.xCordOfEntry - 1;
	intersection->west.trafficLightsPlaceholder.y = centrumY + intersection->west.entryLanes * LANE_WIDTH + 1;



	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if ((y == centrumY) && ((x < intersection->west.xCordOfEntry) || (x>intersection->east.xCordOfEntry))) {
				screen[y][x] = '=';
			}
			else if ((x == centrumX) && ((y < intersection->north.yCordOfEntry) || (y > intersection->south.yCordOfEntry))) {
				screen[y][x] = '|';
			}
			else if ((y > intersection->east.maxYCordOfEntry && y < intersection->east.minYCordOfEntry) && y!=centrumY && x>intersection->east.xCordOfEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '-';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y == intersection->east.maxYCordOfEntry || y == intersection->east.minYCordOfEntry) && y != centrumY && x > intersection->east.xCordOfEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '_';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y > intersection->west.maxYCordOfEntry && y < intersection->west.minYCordOfEntry) && y != centrumY && x < intersection->west.xCordOfEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '-';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y == intersection->west.maxYCordOfEntry || y == intersection->west.minYCordOfEntry) && y != centrumY && x < intersection->west.xCordOfEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '_';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x > intersection->north.minXCordOfEntry && x < intersection->north.maxXCordOfEntry) && x != centrumX && y < intersection->north.yCordOfEntry) {
				if ((x + (centrumX + 1)) % 2 == 1) {
					screen[y][x] = '!';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x == intersection->north.minXCordOfEntry || x == intersection->north.maxXCordOfEntry) && x != centrumX && y < intersection->north.yCordOfEntry) {
				if ((x+(centrumX+1)%2) % 2 == 1) {
					screen[y][x] = '|';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x > intersection->south.minXCordOfEntry && x < intersection->south.maxXCordOfEntry) && x != centrumX && y > intersection->south.yCordOfEntry) {
				if ((x + (centrumX + 1) %2)%2 == 1) {
					screen[y][x] = '!';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x == intersection->south.minXCordOfEntry || x == intersection->south.maxXCordOfEntry) && x != centrumX && y > intersection->south.yCordOfEntry) {
				if ((x + (centrumX + 1) %2) % 2== 1) {
					screen[y][x] = '|';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else {
				screen[y][x] = ' ';
			}
		}
	}

	return 1;
}

int printIntersection(intersection_t* intersection, char screen[HEIGHT][WIDTH]) {
	erase();

	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			mvaddch(y, x, screen[y][x]);
		}
	}

	refresh();
	return 1;
}

// SEED
float generateSeed() {
	srand(time(NULL));
	const float seed = rand();
	return seed;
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
			if ((100 < probabilityForDirection) || (0 > probabilityForDirection)) continue;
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

// WAIT

void wait(double number) {
	int time = clock();
	while ((clock() - time) < number * CLOCKS_PER_SEC) {
		// NONE
	}
}

// ACTION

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
		vehicle = { BUS, 'B', 3, rand(), step};
		break;
	case 2:
		vehicle = { TRUCK, 'T', 4, rand(), step};
		break;
	case 3:
		vehicle = { PRIVILAGED, 'P', 2, rand(), step};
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
		mvprintw(HEIGHT-1, WIDTH - 25, "ERROR! File can't be opened");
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

int setCordsForVehicle(direction_t* direction, int laneNumber, vehicle_t* vehicle, statistics_t* statistics) {
	int centrumX = WIDTH/2, centrumY = HEIGHT/2;
	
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

	switch (direction) {
	case NORTH:
		vehicle.direction_name = NORTH;
		vehicle.laneNumber = rand()%intersection->north.entryLanes;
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
				directionStatistics->lenghtOfJam[i] -= firstVehicle->vehicle.lenght;
				directionStatistics->numberOfVehiclesServiced[i]++;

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



	mvprintw(HEIGHT+1, 2, "Number of waiting cars: ");
	mvprintw(HEIGHT+2, 2, "north lane: %d", carsInJamNorth);
	mvprintw(HEIGHT+3, 2, "east: %d", carsInJamEast);
	mvprintw(HEIGHT +4, 2, "south: %d", carsInJamSouth);
	mvprintw(HEIGHT+5, 2, "west: %d", carsInJamWest);

	refresh();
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



int changeLights(intersection_t* intersection, char screen[HEIGHT][WIDTH], direction_t* direction, int beRed) {
	int x = direction->trafficLightsPlaceholder.x;
	int y = direction->trafficLightsPlaceholder.y;
	if (beRed) {
		screen[y][x] = 'R';

	}
	else {
		screen[y][x] = 'G';

	}
	return 1;
}


int updateLights(intersection_t* intersection, char screen[HEIGHT][WIDTH]) {

	if (intersection->north.trafficLights == GREEN_LIGHT || intersection->south.trafficLights == GREEN_LIGHT) {
		intersection->north.trafficLights = RED_LIGHT;
		intersection->south.trafficLights = RED_LIGHT;
		intersection->east.trafficLights = GREEN_LIGHT;
		intersection->west.trafficLights = GREEN_LIGHT;

		changeLights(intersection, screen, &intersection->north, YES);
		changeLights(intersection, screen, &intersection->south, YES);
		changeLights(intersection, screen, &intersection->east, NO);
		changeLights(intersection, screen, &intersection->west, NO);
	}
	else if (intersection->east.trafficLights == GREEN_LIGHT || intersection->west.trafficLights == GREEN_LIGHT) {
		intersection->north.trafficLights = GREEN_LIGHT;
		intersection->south.trafficLights = GREEN_LIGHT;
		intersection->east.trafficLights = RED_LIGHT;
		intersection->west.trafficLights = RED_LIGHT;


		changeLights(intersection, screen, &intersection->north, NO);
		changeLights(intersection, screen, &intersection->south, NO);
		changeLights(intersection, screen, &intersection->east, YES);
		changeLights(intersection, screen, &intersection->west, YES);
	}
	
	return 1;
}

int sumStats(direction_t direction, statistics_for_direction_t* dirStats) {
	int nLanes = direction.entryLanes-1;
	int nCarsFromDir = 0;
	int nCarsInJam = 0;
	int avgLenghtOfJam = 0;

	
	for ( ; nLanes >= 0; nLanes--) {
		nCarsFromDir += dirStats->numberOfVehiclesServiced[nLanes];
		nCarsInJam += dirStats->carsInJam[nLanes];
		avgLenghtOfJam += dirStats->lenghtOfJam[nLanes] ;
	}
	avgLenghtOfJam = avgLenghtOfJam / direction.entryLanes;

	dirStats->sumOfVehiclesServiced += nCarsFromDir;
	dirStats->sumOfCarsInJam += nCarsInJam;
	dirStats->avgLenghtOfJam = avgLenghtOfJam;

	return 1;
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
	mvprintw(7, 2, "Długość kolejek aut aut: (średnia ze wszystkich pasów)");
	mvprintw(8, 2, "z północnego kierunku: %d", stats->north.avgLenghtOfJam);
	mvprintw(9, 2, "ze wschodniego kierunku: %d", stats->east.avgLenghtOfJam);
	mvprintw(10, 2, "z południowego kierunku: %d", stats->south.avgLenghtOfJam);
	mvprintw(11, 2, "z zachodniego kierunku: %d", stats->west.avgLenghtOfJam);

	// tu reszta
	getch();




	refresh();

	return 1;
}

int createScenario() {
	return 0;
}

int getFirstAxis(intersection_t intersection) {
	if (intersection.step % 2 == 0) {
		if (intersection.east.trafficLights == GREEN_LIGHT) {
			return (EAST + WEST);
		}
		else if (intersection.north.trafficLights == GREEN_LIGHT) {
			return (NORTH + SOUTH);
		}
	}

}

int saveIntersectionMeta(intersection_t* intersection) {
	FILE* file = fopen("vehicles.txt", "a");
	if (file == NULL) {
		mvprintw(HEIGHT - 1, WIDTH - 25, "ERROR! File can't be opened");
		refresh();
		return 2;
	}

	int firstAxis = getFirstAxis(*intersection);

	fprintf(file,
		"north: entry: %d exit: %d, east: entry: %d exit: %d, south: entry: %d exit: %d, west: entry: %d exit: %d, north-south: timeForGreen: %d, timeForRed: %d, west-east: timeForGreen: %d timeForRed: %d, firstAxis: %d\n",
		intersection->north.entryLanes, intersection->north.exitLanes, intersection->east.entryLanes, intersection->east.exitLanes,
		intersection->south.entryLanes, intersection->south.exitLanes, intersection->west.entryLanes, intersection->west.exitLanes,
		intersection->north.timeForGreenLight, intersection->south.timeForRedLight, intersection->east.timeForGreenLight, intersection->east.timeForRedLight, firstAxis);
	fclose(file);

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
	intersection->east.timeForRedLight = intersection->west.timeForRedLight;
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
			//deleteStats(intersction, statistics);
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


int main() {
	int quit = NO;
	char screen[HEIGHT][WIDTH];
	initscr();
	resize_term(HEIGHT*1.5, WIDTH*1.5);
	noecho();
	cbreak();
	curs_set(0);
	keypad(stdscr, TRUE);

	while (quit != YES) {
		int command = printMenu();
		intersection_t intersection;
		statistics_t statistics;
		probability_for_vehicle_t probability;
		int isSimulationConfigured;
		int quitFromSimulation;
		int automaticMode;
		int isInterssectionGenerated;
		unsigned int seed;


		if (command != ERR) {
			switch (command) {
			case 1:
				intersection.step = 0;
				isSimulationConfigured = silumationConfigurator(YES, &intersection, &probability, &statistics);
				int isInterssectionPrinted;
				if (!isSimulationConfigured) return 1;
				isInterssectionGenerated = generateIntersection(&intersection, screen);
				isInterssectionPrinted = printIntersection(&intersection, screen);
				updateCurrentStats(statistics, intersection);

				if (!isInterssectionPrinted) {
					endwin();
					return 1;
				}
				seed = generateSeed();
				srand(seed);
				// gdzieś create new vehicle
					
				nodelay(stdscr, TRUE);
				quitFromSimulation = FALSE;
				automaticMode = FALSE;

				while (!quitFromSimulation) {
					updateLights(&intersection, screen);
					int stepStatus = updateTraffic(&intersection, seed, screen, intersection.step, probability, &statistics, &automaticMode, &quitFromSimulation, FALSE, NULL);
					intersection.step++;

					if (quitFromSimulation || stepStatus == 0) {
						break;
					}

					if (stepStatus != 2 && !automaticMode) {
						checkKeys(&automaticMode, &quitFromSimulation, 0);
					}
				}
				nodelay(stdscr, FALSE);


				if (quitFromSimulation == TRUE) {
					saveIntersectionMeta(&intersection);
					showStats(intersection, &statistics); //przetestuj to
					deleteStats(&statistics);
					freeDirectionsQueues(&intersection);
					//NIEDZIALAJASTATYSTYKI


				}
				
				break;
			case 2:
				intersection_t intersection;
				statistics_t statistics;
				loadScenario(&intersection, &statistics);

				break;

			case 3:
				quit = YES;
				endwin();
				return 0;
				break;
			}
		}
	}
	endwin();
	return 0;
}
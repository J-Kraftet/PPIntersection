#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <curses.h>

#define YES 1
#define NO 0

#define WIDTH 50
#define HEIGHT 20
#define NUMBER_OF_VEHICLES_TO_SPAWN 4
#define MOVE_DISTANCE -5

#define LIMIT_OF_LANES 4
#define LANE_WIDTH 2

#define WAITING_TIME 5
#define NUMBER_OF_OPTIONS 3

// CAR, BUS, TRUCK, PRIVILAGED
#define NUMBER_OF_VEHICLE_TYPES 4

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define RED_COLOR "\033[1;31m"

//ENUMS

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
	unsigned int stepOfSimulationWhenAppeared;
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
} statistics_for_direction_t;

typedef struct {
	statistics_for_direction_t north;
	statistics_for_direction_t east;
	statistics_for_direction_t south;
	statistics_for_direction_t west;
} statistics_t;




int printMenu();
void createNewSimulation();
int printSilumationConfigurator(int isNew, intersection_t* intersection, probability_for_vehicle_t* probability, statistics_t* statistics);
void setNumberOfLanes(direction_name_t direction, intersection_t* intersection, statistics_t* statistics);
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

int printSilumationConfigurator(int isNew, intersection_t *intersection, probability_for_vehicle_t* probability, statistics_t* statistics) {
	intersection->north.name = NORTH;
	intersection->east.name = EAST;
	intersection->south.name = SOUTH;
	intersection->west.name = WEST;


	if (isNew == YES) {
		setNumberOfLanes(NORTH, intersection, statistics);
		setNumberOfLanes(EAST, intersection, statistics);
		setNumberOfLanes(SOUTH, intersection, statistics);
		setNumberOfLanes(WEST, intersection, statistics);
		setProbabilityForVehicles(NORTH, probability);
		setProbabilityForVehicles(EAST, probability);
		setProbabilityForVehicles(SOUTH, probability);
		setProbabilityForVehicles(WEST, probability);

		return 1;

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

int allocateMemoryForStatistics(statistics_for_direction_t* direction, int numberOfLanes) {
	direction->carsInJam = (int*)calloc(numberOfLanes, sizeof(int));
	direction->lenghtOfJam = (int*)calloc(numberOfLanes, sizeof(int));
	direction->numberOfVehiclesServiced = (int*)calloc(numberOfLanes, sizeof(int));


	if (direction->carsInJam == NULL || direction->lenghtOfJam == NULL || direction->numberOfVehiclesServiced == NULL) {
		return 0;
	}

	return 1;
}

void setNumberOfLanes(direction_name_t direction, intersection_t *intersection, statistics_t* statistics) {
	int entryLanes, exitLanes, correctValue;
	const char *directionNames[] = { "north", "east", "south", "west" };
	correctValue = NO;

	
	echo();
	curs_set(1);

	while (correctValue != YES) {
		erase();
		mvprintw(3, 2, "Enter the number of traffic lanes leading from the %s direction\n", directionNames[direction]);
		refresh();
		int isInputCorrect = mvscanw(4, 2, "%d", &entryLanes);

		if (isInputCorrect != YES) continue;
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
		erase();
		mvprintw(3, 2, "Enter the number of traffic lanes exiting the intersection from the %s direction\n", directionNames[direction]);
		refresh();
		int isInputCorrect = mvscanw(4, 2, "%d", &exitLanes);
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

int generateIntersection(intersection_t* intersection, char screen[HEIGHT][WIDTH], statistics_t* statistic) {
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
	intersection->west.distanceFromEntry = intersection->south.xCordOfEntry;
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
			else if ((y > intersection->east.maxYCordOfEntry && y < intersection->east.minYCordOfEntry) && y!=centrumY && x<intersection->west.xCordOfEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '-';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y == intersection->east.maxYCordOfEntry || y == intersection->east.minYCordOfEntry) && y != centrumY && x < intersection->west.xCordOfEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '_';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y > intersection->west.maxYCordOfEntry && y < intersection->west.minYCordOfEntry) && y != centrumY && x > intersection->east.xCordOfEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '-';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y == intersection->west.maxYCordOfEntry || y == intersection->west.minYCordOfEntry) && y != centrumY && x > intersection->east.xCordOfEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '_';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x > intersection->north.minXCordOfEntry && x < intersection->north.maxXCordOfEntry) && x != centrumX && y < intersection->north.yCordOfEntry) {
				if (x % 2 == 1) {
					screen[y][x] = '!';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x == intersection->north.minXCordOfEntry || x == intersection->north.maxXCordOfEntry) && x != centrumX && y < intersection->north.yCordOfEntry) {
				if (x % 2 == 1) {
					screen[y][x] = '|';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x > intersection->south.minXCordOfEntry && x < intersection->south.maxXCordOfEntry) && x != centrumX && y > intersection->south.yCordOfEntry) {
				if (x % 2 == 1) {
					screen[y][x] = '!';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x == intersection->south.minXCordOfEntry || x == intersection->south.maxXCordOfEntry) && x != centrumX && y > intersection->south.yCordOfEntry) {
				if (x % 2 == 1) {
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
		mvprintw(3, 1, "Enter the probability of car incoming from the %s direction\n", directionNames[direction]);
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

vehicle_t generateVehicle(const unsigned int seed, unsigned int step) {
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

direction_name_t generateRandomSpawnDirection(const unsigned int seed, probabilityForVehicle probability) {
	// THERE ARE ONLY 4 DIRECTIONS
	int randomNumber = rand() % 100;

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
		vehicle->x = direction->xCordOfEntry - statistics->east.lenghtOfJam[laneNumber] - 1;
		vehicle->y = centrumY - laneNumber * LANE_WIDTH - 1;


		break;
	case SOUTH:
		vehicle->x = centrumX + laneNumber * LANE_WIDTH + 1;
		vehicle->y = direction->yCordOfEntry + statistics->south.lenghtOfJam[laneNumber] + 1;

		break;
	case WEST:
		vehicle->x = direction->xCordOfEntry + statistics->west.lenghtOfJam[laneNumber] + 1;
		vehicle->y = centrumY + laneNumber * LANE_WIDTH + 1;


		break;
	}

	return 1;
}


int generateNewCarToQueue(intersection_t* intersection, const float seed, unsigned int step, probabilityForVehicle probability, statistics_t* statistics) {
	vehicle_t vehicle = generateVehicle(seed, step);
	direction_name_t direction = generateRandomSpawnDirection(seed, probability); //DODAĆ TU PROBABILITY

	switch (direction) {
	case NORTH:
		vehicle.direction_name = NORTH;
		vehicle.laneNumber = rand()%intersection->north.entryLanes;
		setCordsForVehicle(&intersection->north, vehicle.laneNumber, &vehicle, statistics);
		statistics->north.carsInJam[vehicle.laneNumber]++;
		statistics->north.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 2);
		addToQueue(&intersection->north.carsQueue[vehicle.laneNumber], vehicle);

		break;
	case EAST:
		vehicle.direction_name = EAST;
		vehicle.laneNumber = rand() % intersection->east.entryLanes;
		setCordsForVehicle(&intersection->east, vehicle.laneNumber, &vehicle, statistics);
		statistics->east.carsInJam[vehicle.laneNumber]++;
		statistics->east.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 2);
		addToQueue(&intersection->east.carsQueue[vehicle.laneNumber], vehicle);



		break;
	case SOUTH:
		vehicle.direction_name = SOUTH;
		vehicle.laneNumber = rand() % intersection->south.entryLanes;
		setCordsForVehicle(&intersection->south, vehicle.laneNumber, &vehicle, statistics);
		statistics->south.carsInJam[vehicle.laneNumber]++;
		statistics->south.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 2);
		addToQueue(&intersection->south.carsQueue[vehicle.laneNumber], vehicle);



		break;
	case WEST:
		vehicle.direction_name = WEST;
		vehicle.laneNumber = rand() % intersection->west.entryLanes;
		setCordsForVehicle(&intersection->west, vehicle.laneNumber, &vehicle, statistics);
		statistics->west.carsInJam[vehicle.laneNumber]++;
		statistics->west.lenghtOfJam[vehicle.laneNumber] += (vehicle.lenght + 2);
		addToQueue(&intersection->west.carsQueue[vehicle.laneNumber], vehicle);


		break;
	}
	return 1;
}

int moveTraffic(intersection_t* intersection, direction_name_t directionName, statistics_t* statistics) {
	if (intersection == NULL) return 0;

	int deltaX = 0, deltaY = 0;
	direction_t* direction;
	statistics_for_direction_t* directionStatistics;

	switch (directionName) {
	case NORTH:
		direction = &intersection->north;
		directionStatistics = &statistics->north;
		deltaY = 5; 
		break;

	case SOUTH: 
		direction = &intersection->south;
		directionStatistics = &statistics->south;

		deltaY = -5;
		break;
	case EAST:
		direction = &intersection->east;
		directionStatistics = &statistics->east;

		deltaX = -5;
		break;
	case WEST:
		direction = &intersection->west;
		directionStatistics = &statistics->west;

		deltaX = 5;
		break;

	default:
		return 0;
	}

	for (int i = 0; i < direction->entryLanes; i++) {
		queue_t* current = direction->carsQueue[i].next;
		if (current != NULL && directionStatistics != NULL && directionStatistics->lenghtOfJam[i] > 0) {
			directionStatistics->lenghtOfJam[i]--;
		}

		while (current != NULL) {
			current->vehicle.x += deltaX;
			current->vehicle.y += deltaY;
			current = current->next;
		}

		queue_t* firstVehicle = direction->carsQueue[i].next;
		if (firstVehicle != NULL) {
			int rearX = firstVehicle->vehicle.x - deltaX * (firstVehicle->vehicle.lenght - 1);
			int rearY = firstVehicle->vehicle.y - deltaY * (firstVehicle->vehicle.lenght - 1);

			int outOfBounds = 0;
			switch (directionName) {
			case NORTH:
				if (rearY >= HEIGHT) outOfBounds = 1;
				break;
			case SOUTH:
				if (rearY < 0) outOfBounds = 1;
				break;
			case EAST:
				if (rearX < 0) outOfBounds = 1;
				break;
			case WEST:
				if (rearX >= WIDTH) outOfBounds = 1;
				break;
			}

			if (outOfBounds) {
				removeFromQueue(&direction->carsQueue[i]);
				if (directionStatistics != NULL && directionStatistics->carsInJam[i] > 0) {
					directionStatistics->carsInJam[i]--;
				}
			}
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
			for (int len = 0; len < current->vehicle.lenght; len++) {
				int x = current->vehicle.x - deltaX * len;
				int y = current->vehicle.y - deltaY * len;
				if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
					screen[y][x] = ' ';
				}
			}
			current = current->next;
		}
	}
}

int updateTraffic(intersection_t* intersection, const float seed, char screen[HEIGHT][WIDTH], unsigned int step, probabilityForVehicle probability, statistics_t* statistics) {
	for (int i = NUMBER_OF_VEHICLES_TO_SPAWN; i > 0; i--) {
		generateNewCarToQueue(intersection, seed, step, probability, statistics);
	}
	
	if (intersection->north.trafficLights == GREEN_LIGHT && intersection->south.trafficLights == GREEN_LIGHT) {
		for (int j = 0; j < 5; j++) {
			clearTraffic(&intersection->north, screen, NORTH);
			clearTraffic(&intersection->south, screen, SOUTH);
			moveTraffic(intersection, NORTH, statistics);
			moveTraffic(intersection, SOUTH, statistics);
			drawTraffic(&intersection->north, screen, NORTH);
			drawTraffic(&intersection->south, screen, SOUTH);
			drawTraffic(&intersection->east, screen, EAST);
			drawTraffic(&intersection->east, screen, WEST);


			printIntersection(intersection, screen);
			wait(0.01);
		}
	}
	else {
		for (int j = 0; j < 5; j++) {
			clearTraffic(&intersection->east, screen, EAST);
			clearTraffic(&intersection->west, screen, WEST);
			moveTraffic(intersection, EAST, statistics);
			moveTraffic(intersection, WEST, statistics);
			
			drawTraffic(&intersection->north, screen, NORTH);
			drawTraffic(&intersection->south, screen, SOUTH);
			drawTraffic(&intersection->east, screen, EAST);
			drawTraffic(&intersection->east, screen, WEST);


			printIntersection(intersection, screen);
			wait(0.01);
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


int updateLights(intersection_t* intersection, char screen[HEIGHT][WIDTH], int step) {
	if (step == 0) {
		intersection->north.trafficLights = RED_LIGHT;
		intersection->south.trafficLights = RED_LIGHT;
		intersection->east.trafficLights = GREEN_LIGHT;
		intersection->west.trafficLights = GREEN_LIGHT;

		
		changeLights(intersection, screen, &intersection->north, NO);
		changeLights(intersection, screen, &intersection->south, NO);
		changeLights(intersection, screen, &intersection->east, YES);
		changeLights(intersection, screen, &intersection->west, YES);

		

	}
	else {
		intersection->east.trafficLights = GREEN_LIGHT;
		intersection->west.trafficLights = GREEN_LIGHT;
		intersection->east.trafficLights = RED_LIGHT;
		intersection->west.trafficLights = RED_LIGHT;

		
		changeLights(intersection, screen, &intersection->north, YES);
		changeLights(intersection, screen, &intersection->south, YES);
		changeLights(intersection, screen, &intersection->east, NO);
		changeLights(intersection, screen, &intersection->west, NO);

	}
	return 1;
}

int main() {
	int quit = NO;
	char screen[HEIGHT][WIDTH];
	initscr();
	noecho();
	cbreak();
	curs_set(0);
	keypad(stdscr, TRUE);

	while (quit != YES) {
		int command = printMenu();
		intersection_t intersection;
		statistics_t statistics;
		int step;
		probability_for_vehicle_t probability;
		int isSimulationConfigured;

		if (command != ERR) {
			switch (command) {
			case 1:
				step = 0;
				isSimulationConfigured = printSilumationConfigurator(YES, &intersection, &probability, &statistics);
				int isInterssectionPrinted;
				if (isSimulationConfigured) {
					int isInterssectionGenerated = generateIntersection(&intersection, screen, &statistics);
					isInterssectionPrinted = printIntersection(&intersection, screen);
					if (!isInterssectionPrinted) {
						endwin();
						return 1;
					}
					const unsigned int seed = generateSeed();
					srand(seed);

					
					int paused = NO;
					nodelay(stdscr, TRUE);

					while (!paused) {
						updateLights(&intersection, screen, step%2);
						updateTraffic(&intersection, seed, screen, step, probability, &statistics);
						printIntersection(&intersection, screen);
						refresh();
						step++;
						wait(WAITING_TIME * 1);
						// TU SPRAWDZIĆ JAKIE DOSTAJEMY KLAWISZE I NA ICH PODSTAWIE ZROBIĆ TRYB CIĄGŁY LUB KROKOWY

						int key = getch();
						if (key == 'P' || key == 'p') {
							paused = YES;
						}
					}
					nodelay(stdscr, FALSE);
					break;
				}
				else {

				}
				

				break;
			case 2:
				//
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
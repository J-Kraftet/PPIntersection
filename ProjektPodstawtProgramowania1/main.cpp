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




int printMenu();
void createNewSimulation();
int printSilumationConfigurator(int isNew, intersection_t* intersection, probability_for_vehicle_t* probability);
void setNumberOfLanes(direction_name_t direction, intersection_t* intersection);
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

int printSilumationConfigurator(int isNew, intersection_t *intersection, probability_for_vehicle_t* probability) {
	intersection->north.name = NORTH;
	intersection->east.name = EAST;
	intersection->south.name = SOUTH;
	intersection->west.name = WEST;


	if (isNew == YES) {
		setNumberOfLanes(NORTH, intersection);
		setNumberOfLanes(EAST, intersection);
		setNumberOfLanes(SOUTH, intersection);
		setNumberOfLanes(WEST, intersection);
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

void setNumberOfLanes(direction_name_t direction, intersection_t *intersection) {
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

				correctValue = YES;
				break;
			case EAST:
				intersection->east.entryLanes = entryLanes;
				allocateMemoryForQueues(&intersection->east);

				correctValue = YES;

				break;
			case SOUTH:
				intersection->south.entryLanes = entryLanes;
				allocateMemoryForQueues(&intersection->south);

				correctValue = YES;

				break;
			case WEST:
				intersection->west.entryLanes = entryLanes;
				allocateMemoryForQueues(&intersection->west);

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
	srand(seed);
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

//int drawTraffic(direction_t* direction, char screen[HEIGHT][WIDTH], direction_name_t direction_name) {
//	int y = 0, x = 0, deltaX = 0, deltaY = 0;
//	int centrumX = WIDTH / 2;
//	int centrumY = HEIGHT / 2;
//
//	switch (direction_name) {
//	case NORTH:
//		y = direction->yCordOfEntry -1;
//		x = centrumX-1;
//		deltaX = 0;
//		deltaY = -1;
//
//		break;
//	case EAST:
//		y = centrumY-1;
//		x = direction->xCordOfEntry +1;
//		deltaX = 1;
//		deltaY = 0;
//		break;
//	case SOUTH:
//		y = direction->yCordOfEntry +1;
//		x = centrumX+1;
//		deltaX = 0;
//		deltaY = 1;
//
//		break;
//	case WEST:
//		y = centrumY+1;
//		x = direction->xCordOfEntry -1;
//		deltaX = -1;
//		deltaY = 0;
//		break;
//	default:
//		y = centrumY;
//		x = centrumX;
//		deltaX = 0;
//		deltaY = 0;
//		return 2;
//	}
//
//	int lenghtOfJam = 0;
//	queue_t* current = direction->carsQueue.next;
//	//if (centrum - 1 > minimumCord) {
//		while (current != NULL) {
//			if (lenghtOfJam + current->vehicle.lenght > direction->distanceFromEntry) {
//				break;
//			}
//			lenghtOfJam += current->vehicle.lenght;
//
//			for (int charsToDraw = current->vehicle.lenght; charsToDraw > 0; charsToDraw--) {
//				if (y < 0 || y>=HEIGHT || x < 0 || x>=WIDTH) break;
//				screen[y][x] = current->vehicle.identifier;
//				y += deltaY;
//				x += deltaX;
//				current->vehicle.x = x;
//				current->vehicle.y = y;
//				current->vehicle.distanceFromLights = lenghtOfJam;
//			}
//
//			current = current->next;
//			x += deltaX;
//			y += deltaY;
//			lenghtOfJam += 1;
//		//}
//	}
//	return 1;
//}

 

int generateNewCarToQueue(intersection_t* intersection, const float seed, unsigned int step, probabilityForVehicle probability) {
	vehicle_t vehicle = generateVehicle(seed, step);
	direction_name_t direction = generateRandomSpawnDirection(seed, probability); //DODAĆ TU PROBABILITY

	switch (direction) {
	case NORTH:
		vehicle.direction_name = NORTH;
		vehicle.laneNumber = rand()%intersection->north.entryLanes;
		addToQueue(&intersection->north.carsQueue[vehicle.laneNumber], vehicle);



		break;
	case EAST:
		vehicle.direction_name = EAST;
		vehicle.laneNumber = rand() % intersection->east.entryLanes;
		addToQueue(&intersection->east.carsQueue[vehicle.laneNumber], vehicle);



		break;
	case SOUTH:
		vehicle.direction_name = SOUTH;
		vehicle.laneNumber = rand() % intersection->south.entryLanes;
		addToQueue(&intersection->south.carsQueue[vehicle.laneNumber], vehicle);



		break;
	case WEST:
		vehicle.direction_name = WEST;
		vehicle.laneNumber = rand() % intersection->west.entryLanes;
		addToQueue(&intersection->west.carsQueue[vehicle.laneNumber], vehicle);


		break;
	}
	return 1;
}

int moveTraffic(intersection_t* intersection, direction_name_t directionName) {
	if (intersection == NULL) return 0;

	int deltaX = 0, deltaY = 0;
	direction_t* direction;

	switch (directionName) {
	case NORTH:
		direction = &intersection->north;
		deltaY = 1; 
		break;

	case SOUTH: 
		direction = &intersection->south;
		deltaY = -1;
		break;
	case EAST:
		direction = &intersection->east;
		deltaX = -1;
		break;
	case WEST:
		direction = &intersection->west;
		deltaX = 1;
		break;

	default:
		return 0;
	}

	for (int i = 0; i < direction->entryLanes; i++) {
		queue_t* current = direction->carsQueue[i].next;
		while (current != NULL) {
			current->vehicle.x += deltaX;
			current->vehicle.y += deltaY;
			current = current->next;
		}

		queue_t* firstVehicle = direction->carsQueue[i].next;
		if (firstVehicle != NULL) {
			if (firstVehicle->vehicle.x < 0 || firstVehicle->vehicle.x >= WIDTH || firstVehicle->vehicle.y < 0 || firstVehicle->vehicle.y >= HEIGHT) {
				removeFromQueue(&direction->carsQueue[i]);
			}
		}
	}
	

	

	return 1;
}

//int moveTraffic(intersection_t* intersection, char screen[HEIGHT][WIDTH], direction_name_t directionName) {
//	if (intersection == NULL) return 0;
//
//	int deltaX = 0, deltaY = 0;
//	direction_t* direction;
//	switch (directionName) {
//	case NORTH:
//		direction = &intersection->north;
//		deltaX = 0;
//		deltaY = MOVE_DISTANCE;
//		break;
//	case SOUTH:
//		direction = &intersection->south;
//		deltaX = 0;
//		deltaY = -MOVE_DISTANCE;
//		break;
//	case EAST:
//		direction = &intersection->east;
//		deltaX = -MOVE_DISTANCE;
//		deltaY = 0;
//		break;
//	case WEST:
//		direction = &intersection->west;
//		deltaX = MOVE_DISTANCE;
//		deltaY = 0;
//		break;
//	default:
//		return 0;
//	}
//
//	if (direction == NULL) return 0;
//	queue_t* current = direction->carsQueue.next;
//
//	static queue_t* temporaryVehicles;
//	queueInit(temporaryVehicles);
//
//
//	while (current != NULL) {
//		removeFromQueue(current);
//		current->vehicle.x += deltaX;
//		current->vehicle.y += deltaY;
//		//current->vehicle.distanceFromLights -= MOVE_DISTANCE;
//		if (current->vehicle.x >= WIDTH || current->vehicle.x < 0 || current->vehicle.y < 0 || current->vehicle.y >= HEIGHT) {
//			removeFromQueue(temporaryVehicles);
//			current = current->next;
//			continue;
//		}
//		screen[current->vehicle.y][current->vehicle.x] = current->vehicle.identifier;
//		addToQueue(temporaryVehicles, current->vehicle);
//		current = current->next;
//
//	}
//
//	return 1;
//}

int updateTraffic(intersection_t* intersection, const float seed, char screen[HEIGHT][WIDTH], unsigned int step, probabilityForVehicle probability) {
	for (int i = NUMBER_OF_VEHICLES_TO_SPAWN; i > 0; i--) {
		generateNewCarToQueue(intersection, seed, step, probability);
	}
	
	if (intersection->north.trafficLights == GREEN_LIGHT && intersection->south.trafficLights == GREEN_LIGHT) {
		for (int j = 0; j < 5; j++) {
			moveTraffic(intersection, NORTH);
			moveTraffic(intersection, SOUTH);
			drawTraffic(&intersection->north, screen, NORTH);
			drawTraffic(&intersection->south, screen, SOUTH);
			drawTraffic(&intersection->east, screen, EAST);
			drawTraffic(&intersection->east, screen, EAST);


			printIntersection(intersection, screen);
			wait(0.01);
		}
	}
	else {
		for (int j = 0; j < 5; j++) {
			moveTraffic(intersection, EAST);
			moveTraffic(intersection, WEST);
			
			drawTraffic(&intersection->north, screen, NORTH);
			drawTraffic(&intersection->south, screen, SOUTH);
			drawTraffic(&intersection->east, screen, EAST);
			drawTraffic(&intersection->east, screen, EAST);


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
		int step;
		probability_for_vehicle_t probability;
		int isSimulationConfigured;

		if (command != ERR) {
			switch (command) {
			case 1:
				step = 0;
				isSimulationConfigured = printSilumationConfigurator(YES, &intersection, &probability);
				int isInterssectionPrinted;
				if (isSimulationConfigured) {
					int isInterssectionGenerated = generateIntersection(&intersection, screen);
					isInterssectionPrinted = printIntersection(&intersection, screen);
					if (!isInterssectionPrinted) {
						endwin();
						return 1;
					}
					const unsigned int seed = generateSeed();
					srand(seed);

					//queueInit(&intersection.north.carsQueue);
					//queueInit(&intersection.east.carsQueue);
					//queueInit(&intersection.west.carsQueue);
					//queueInit(&intersection.south.carsQueue);

					
					int paused = NO;
					nodelay(stdscr, TRUE);

					while (!paused) {
						updateLights(&intersection, screen, step%2);
						updateTraffic(&intersection, seed, screen, step, probability);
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
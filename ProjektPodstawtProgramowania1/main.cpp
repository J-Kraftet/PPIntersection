#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define YES 1
#define NO 0

#define WIDTH 50
#define HEIGHT 20

#define LIMIT_OF_LANES 4
#define LANE_WIDTH 2

#define WAITING_TIME 5

// CAR, BUS, TRUCK, PRIVILAGED
#define NUMBER_OF_VEHICLE_TYPES 4;

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define RED_COLOR "\033[1;31m"



// STRUCTURES

typedef struct vehicle {
	unsigned char type;
	char identifier;
	unsigned char lenght;
} vehicle_t;

typedef struct queue {
	vehicle_t vehicle;
	struct queue* next;
} queue_t;

typedef struct {
	int entryLanes;
	int exitLanes;
	int trafficLights;
	queue_t carsQueue;
} direction_t;

typedef struct {
	direction_t north;
	direction_t east;
	direction_t south;
	direction_t west;

} intersection_t;



typedef struct probabilityForCar {
	char northEntry;
	char eastEntry;
	char southEntry;
	char westEntry;
} probability_for_car_t;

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



void printMenu();
void createNewSimulation();
void printSilumationConfigurator(int isNew);
void setNumberOfLanes(direction_name_t direction, intersection_t* intersection);
void setProbabilityForVehicles(direction_name_t direction, probability_for_car_t* probabilityStruct);

// BUFFER
void clearBuffer(void) {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
}

//MENU

void printMenu() {
	printf(BOLD "MENU:\n" RESET);
	printf("Enter the option number\n");
	printf("1: Create new simulation\n");
	printf("2: Load simulation\n");
	printf("3: Quit\n");
}

//Interfejs

int printSilumationConfigurator(int isNew, intersection_t *intersection, probability_for_car_t* probability) {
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

void setNumberOfLanes(direction_name_t direction, intersection_t *intersection) {
	int entryLanes, exitLanes, correctValue;
	const char *directionNames[] = { "north", "east", "south", "west" };
	correctValue = NO;
	while (correctValue != YES) {
		printf("Enter the number of traffic lanes leading from the %s direction\n", directionNames[direction]);
		int isInputCorrect = scanf("%d", &entryLanes);
		clearBuffer();
		if (isInputCorrect != YES) continue;
		if ((1 > entryLanes) || (LIMIT_OF_LANES <= entryLanes)) continue;
		else {
			switch (direction) {
			case NORTH:
				intersection->north.entryLanes = entryLanes;
				correctValue = YES;
				break;
			case EAST:
				intersection->east.entryLanes = entryLanes;
				correctValue = YES;

				break;
			case SOUTH:
				intersection->south.entryLanes = entryLanes;
				correctValue = YES;

				break;
			case WEST:
				intersection->west.entryLanes = entryLanes;
				correctValue = YES;

				break;
			}
		}
	}
	
	correctValue = NO;
	while (correctValue != YES) {
		printf("Enter the number of traffic lanes exiting the intersection from the %s direction\n", directionNames[direction]);
		int isInputCorrect = scanf("%d", &exitLanes);
		clearBuffer();
		if (isInputCorrect != YES) continue;
		if ((1 > exitLanes) || (LIMIT_OF_LANES <= exitLanes)) continue;
		else {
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
	}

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
	
	int xCordOfWesternEntry = centrumX - maxValue(intersection->north.entryLanes, intersection->south.exitLanes) * LANE_WIDTH;
	int xCordOfEasternEntry = centrumX + maxValue(intersection->south.entryLanes, intersection->north.exitLanes) * LANE_WIDTH;
	int yCordOfNorthernEntry = centrumY - maxValue(intersection->east.entryLanes, intersection->west.exitLanes) * LANE_WIDTH;
	int yCordOfSouthernEntry = centrumY + maxValue(intersection->west.entryLanes, intersection->east.exitLanes) * LANE_WIDTH;

	int maxYCordOfWesternEntry = centrumY - intersection->west.exitLanes * LANE_WIDTH;
	int maxYCordOfEasternEntry = centrumY - intersection->east.entryLanes * LANE_WIDTH;
	int minYCordOfWesternEntry = centrumY + intersection->west.entryLanes * LANE_WIDTH;
	int minYCordOfEasternEntry = centrumY + intersection->east.exitLanes * LANE_WIDTH;
	int maxXCordOfNorthernEntry = centrumX + intersection->north.exitLanes * LANE_WIDTH;
	int maxXCordOfSouthernEntry = centrumX + intersection->south.entryLanes * LANE_WIDTH;
	int minXCordOfNorthernEntry = centrumX - intersection->north.entryLanes * LANE_WIDTH;
	int minXCordOfSouthernEntry = centrumX - intersection->south.exitLanes * LANE_WIDTH;

	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if ((y == centrumY) && ((x < xCordOfWesternEntry) || (x>xCordOfEasternEntry))) {
				screen[y][x] = '=';
			}
			else if ((x == centrumX) && ((y < yCordOfNorthernEntry) || (y > yCordOfSouthernEntry))) {
				screen[y][x] = '|';
			}
			else if ((y > maxYCordOfEasternEntry && y < minYCordOfEasternEntry) && y!=centrumY && x<xCordOfWesternEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '-';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y == maxYCordOfEasternEntry || y == minYCordOfEasternEntry) && y != centrumY && x < xCordOfWesternEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '_';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y > maxYCordOfWesternEntry && y < minYCordOfWesternEntry) && y != centrumY && x > xCordOfEasternEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '-';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((y == maxYCordOfWesternEntry || y == minYCordOfWesternEntry) && y != centrumY && x > xCordOfEasternEntry) {
				if (y % 2 == 0) {
					screen[y][x] = '_';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x > minXCordOfNorthernEntry && x < maxXCordOfNorthernEntry) && x != centrumX && y < yCordOfNorthernEntry) {
				if (x % 2 == 1) {
					screen[y][x] = '!';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x == minXCordOfNorthernEntry || x == maxXCordOfNorthernEntry) && x != centrumX && y < yCordOfNorthernEntry) {
				if (x % 2 == 1) {
					screen[y][x] = '|';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x > minXCordOfSouthernEntry && x < maxXCordOfSouthernEntry) && x != centrumX && y > yCordOfSouthernEntry) {
				if (x % 2 == 1) {
					screen[y][x] = '!';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x == minXCordOfSouthernEntry || x == maxXCordOfSouthernEntry) && x != centrumX && y > yCordOfSouthernEntry) {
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
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			printf("%c", screen[y][x]);
		}
		printf("\n");
	}

	return 1;
}

// SEED
float generateSeed() {
	srand(time(NULL));
	const float seed = rand();
	return seed;
}

// PROBABILITY
void setProbabilityForVehicles(direction_name_t direction, probability_for_car_t* probabilityStruct) {
	int probabilityForDirection, correctValue;
	const char* directionNames[] = { "north", "east", "south", "west" };
	correctValue = NO;
	while (correctValue != YES) {
		printf("Enter the probability of car incoming from the %s direction\n", directionNames[direction]);
		if (scanf("%d", &probabilityForDirection) > 0) {
			if ((100 < probabilityForDirection) || (0 > probabilityForDirection)) continue;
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
			clearBuffer();
		}
	}
}

// QUEUE
void queueInit(queue_t* head) {
	head->next = NULL;
}

void addToQueue(queue_t* q, vehicle_t vehicle) {
	queue_t* x = (queue_t*)malloc(sizeof(queue_t));
	if (x == NULL) return;

	x->vehicle;
	x->next = q->next;
	q->next = x;
}

void removeFromQueue(queue_t* q) {
	if (q->next != NULL) {
		void* x = q->next;
		q->next = q->next->next;
		free(x);
	}
}

// WAIT

void wait(double number) {
	int time = clock();
	while ((clock() - time) < number * CLOCKS_PER_SEC) {
		// NONE
	}
}

// ACTION

vehicle_t generateVehicle(const float seed) {
	srand(seed);
	int randomNumber = rand() % NUMBER_OF_VEHICLE_TYPES;
	vehicle_t vehicle;

	switch (randomNumber) {
	case 0:
		vehicle.type = CAR;
		vehicle.identifier = 'C';
		vehicle.lenght = 1;

		break;
	case 1:
		vehicle = { BUS, 'B', 3 };
		break;
	case 2:
		vehicle = { TRUCK, 'T', 4 };
		break;
	case 3:
		vehicle = { PRIVILAGED, 'P', 2 };
		break;
	default:
		vehicle.type = CAR;
		vehicle.identifier = 'C';
		vehicle.lenght = 1;

		break;
	}

	return vehicle;

}

direction_name_t generateRandomSpawnDirection(const float seed) {
	srand(seed);
	// THERE ARE ONLY 4 DIRECTIONS
	int randomNumber = rand() % 4;

	direction_name_t direction;

	switch (randomNumber) {
	case 0:
		direction = NORTH;
		break;
	case 1:
		direction = EAST;
		break;
	case 2:
		direction = SOUTH;

		break;
	case 3:
		direction = WEST;
		break;
	}

	return direction;
}

int updateTraffic(intersection_t* intersection, const float seed) {
	vehicle_t vehicle = generateVehicle(seed);
	direction_name_t direction = generateRandomSpawnDirection(seed);
	
	switch (direction) {
	case NORTH: 
		addToQueue(&intersection->north.carsQueue, vehicle);

		break;
	case EAST:
		addToQueue(&intersection->east.carsQueue, vehicle);

		break;
	case WEST:
		addToQueue(&intersection->south.carsQueue, vehicle);

		break;
	case SOUTH:
		addToQueue(&intersection->west.carsQueue, vehicle);
		break;
	}

	static int x = getXCordOfWesternEntry(intersection);

	


	return 1;
}

int main() {
	int quit = 0;
	char screen[HEIGHT][WIDTH];

	while (quit != YES) {
		printMenu();
		char command;
		char isInputCorrect = scanf("%c", &command);
		intersection_t intersection;
		float step;
		probability_for_car_t probability;
		int isSimulationConfigured;

		if (isInputCorrect == YES) {
			switch (command) {
			case '1':
				step = 0;
				isSimulationConfigured = printSilumationConfigurator(YES, &intersection, &probability);
				int isInterssectionPrinted;
				if (isSimulationConfigured) {
					int isInterssectionGenerated = generateIntersection(&intersection, screen);
					isInterssectionPrinted = printIntersection(&intersection, screen);
					if (!isInterssectionPrinted) return 1;
					const unsigned int seed = generateSeed();
					queueInit(&intersection.north.carsQueue);
					queueInit(&intersection.east.carsQueue);
					queueInit(&intersection.west.carsQueue);
					queueInit(&intersection.north.carsQueue);

					int paused = NO;
					

					while (!paused) {
						wait(WAITING_TIME);
						updateTraffic(&intersection, seed);
						step++;
					}
					
					
				}
				else {

				}
				

				break;
			case '2':
				//
				break;

			case '3':
				quit = 1;
				return 0;
				break;
			}
		}
	}

	return 0;
}
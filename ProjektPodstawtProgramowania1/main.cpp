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
	int x;
	int y;
} traffic_ligts_placeholder_t;

typedef struct {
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
	printf("\033[2J\033[H");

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

int drawTraffic(direction_t* direction, char screen[HEIGHT][WIDTH], direction_name_t direction_name) {
	int y, x, deltaX, deltaY;
	int centrumX = WIDTH / 2;
	int centrumY = HEIGHT / 2;

	switch (direction_name) {
	case NORTH:
		y = direction->yCordOfEntry -1;
		x = centrumX-1;
		deltaX = 0;
		deltaY = -1;

		break;
	case EAST:
		y = centrumY-1;
		x = direction->xCordOfEntry +1;
		deltaX = 1;
		deltaY = 0;
		break;
	case SOUTH:
		y = direction->yCordOfEntry +1;
		x = centrumX+1;
		deltaX = 0;
		deltaY = 1;

		break;
	case WEST:
		y = centrumY+1;
		x = direction->xCordOfEntry -1;
		deltaX = -1;
		deltaY = 0;
		break;
	}

	int lenghtOfJam = 0;
	queue_t* current = direction->carsQueue.next;
	//if (centrum - 1 > minimumCord) {
		while (current != NULL) {
			if (lenghtOfJam + current->vehicle.lenght > direction->distanceFromEntry) {
				break;
			}
			lenghtOfJam += current->vehicle.lenght;

			for (int charsToDraw = current->vehicle.lenght; charsToDraw > 0; charsToDraw--) {
				if (y < 0 || y>=HEIGHT || x < 0 || x>=WIDTH) break;
				screen[y][x] = current->vehicle.identifier;
				y += deltaY;
				x += deltaX;
			}

			current = current->next;
			x += deltaX;
			y += deltaY;
			lenghtOfJam += 1;
		//}
	}
	return 1;
}

int updateTraffic(intersection_t* intersection, const float seed, char screen[HEIGHT][WIDTH]) {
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
		
	// TESTOWY
	addToQueue(&intersection->east.carsQueue, vehicle);
	addToQueue(&intersection->east.carsQueue, vehicle);
	addToQueue(&intersection->west.carsQueue, vehicle);
	addToQueue(&intersection->west.carsQueue, vehicle);
	addToQueue(&intersection->west.carsQueue, vehicle);
	addToQueue(&intersection->west.carsQueue, vehicle);
	// /TESTOWY

	drawTraffic(&intersection->north, screen, NORTH);
	drawTraffic(&intersection->east, screen, EAST);
	drawTraffic(&intersection->south, screen, SOUTH);
	drawTraffic(&intersection->west, screen, WEST);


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
	int quit = 0;
	char screen[HEIGHT][WIDTH];

	while (quit != YES) {
		printMenu();
		char command;
		char isInputCorrect = scanf("%c", &command);
		intersection_t intersection;
		int step;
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
					queueInit(&intersection.south.carsQueue);
					
					int paused = NO;
					

					while (!paused) {
						updateTraffic(&intersection, seed, screen);
						updateLights(&intersection, screen, step%2);
						printIntersection(&intersection, screen);
						step++;
						wait(WAITING_TIME * 1);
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
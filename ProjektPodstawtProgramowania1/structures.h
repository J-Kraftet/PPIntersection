#pragma once
#define _CRT_SECURE_NO_WARNINGS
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
	double timeOfSpawn;
	double avgTimeOfWaiting;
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
	int maxLenghtOfJam;
	int avgTimeOfWaitingSum;
	int avgTimeOfWaiting;
} statistics_for_direction_t;

typedef struct {
	statistics_for_direction_t north;
	statistics_for_direction_t east;
	statistics_for_direction_t south;
	statistics_for_direction_t west;
} statistics_t;

#include "intersection.h"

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
	intersection->east.trafficLightsPlaceholder.x = intersection->east.xCordOfEntry + 1;
	intersection->east.trafficLightsPlaceholder.y = centrumY - intersection->east.entryLanes * LANE_WIDTH - 1;
	intersection->south.trafficLightsPlaceholder.x = centrumX + intersection->south.entryLanes * LANE_WIDTH + 1;
	intersection->south.trafficLightsPlaceholder.y = intersection->south.yCordOfEntry + 1;
	intersection->west.trafficLightsPlaceholder.x = intersection->west.xCordOfEntry - 1;
	intersection->west.trafficLightsPlaceholder.y = centrumY + intersection->west.entryLanes * LANE_WIDTH + 1;

	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if ((y == centrumY) && ((x < intersection->west.xCordOfEntry) || (x > intersection->east.xCordOfEntry))) {
				screen[y][x] = '=';
			}
			else if ((x == centrumX) && ((y < intersection->north.yCordOfEntry) || (y > intersection->south.yCordOfEntry))) {
				screen[y][x] = '|';
			}
			else if ((y > intersection->east.maxYCordOfEntry && y < intersection->east.minYCordOfEntry) && y != centrumY && x > intersection->east.xCordOfEntry) {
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
				if ((x + (centrumX + 1) % 2) % 2 == 1) {
					screen[y][x] = '|';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x > intersection->south.minXCordOfEntry && x < intersection->south.maxXCordOfEntry) && x != centrumX && y > intersection->south.yCordOfEntry) {
				if ((x + (centrumX + 1) % 2) % 2 == 1) {
					screen[y][x] = '!';
				}
				else {
					screen[y][x] = ' ';
				}
			}
			else if ((x == intersection->south.minXCordOfEntry || x == intersection->south.maxXCordOfEntry) && x != centrumX && y > intersection->south.yCordOfEntry) {
				if ((x + (centrumX + 1) % 2) % 2 == 1) {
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

int getFirstAxis(intersection_t intersection) {
	if (intersection.east.trafficLights == GREEN_LIGHT) {
		if (intersection.step % 2 == 0) {
			return (EAST + WEST);
		}
		else return (NORTH + SOUTH);
	}
	else if (intersection.north.trafficLights == GREEN_LIGHT) {
		if (intersection.step % 2 == 0) {
			return (NORTH + SOUTH);

		} else return (EAST + WEST);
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

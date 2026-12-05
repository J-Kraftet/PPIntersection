#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "structures.h"
#include "queue.h"
#include "configuration.h"
#include "stats.h"
#include "traffic.h"
#include "vehicles.h"
#include "intersection.h"
#include "loadScenario.h"


//MAIN

int main() {
	int quit = NO;
	char screen[HEIGHT][WIDTH];
	initscr();
	resize_term(HEIGHT*1.5, WIDTH*1.5);
	noecho();
	cbreak();
	curs_set(0);
	keypad(stdscr, TRUE);

	//NADPISYWAĆVEHICLES.TXT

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
		FILE* clearFile;


		if (command != ERR) {
			switch (command) {
			case 1:
				clearFile = fopen("vehicles.txt", "w");
				if (clearFile != NULL) fclose(clearFile);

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
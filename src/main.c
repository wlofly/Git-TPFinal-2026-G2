/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"

int main(void)
{
    srand((unsigned int) time(NULL));

    Cell **grid = createRandomGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : impossible d'allouer la grille.\n");
        return EXIT_FAILURE;
    }

    int generation = 0;
    int option = -1;

    printGrid(grid, generation);

    while (option != 0) {
        printMenu();
        option = askInt("Votre choix : ");

        switch (option) {
            case 0:
                printf("Au revoir !\n");
                break;
            case 1:
                if (nextGeneration(grid) != 0) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    option = 0;
                    break;
                }
                generation++;
                printGrid(grid, generation);
                break;
            case 2: {
                int n;
                do {
                    n = askInt("Nombre de générations (1-1000) : ");
                } while (n < 1 || n > 1000);

                for (int k = 0; k < n; k++) {
                    Cell **previous = copyGrid(grid);
                    if (previous == NULL || nextGeneration(grid) != 0) {
                        freeGrid(previous);
                        fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                        option = 0;
                        break;
                    }
                    generation++;
                    printGrid(grid, generation);

                    int stable = gridsAreEqual(previous, grid);
                    freeGrid(previous);

                    if (countAliveCells(grid) == 0) {
                        printf("Population éteinte à la génération %d.\n", generation);
                        break;
                    }
                    if (stable) {
                        printf("Population stable depuis la génération %d.\n", generation);
                        break;
                    }
                }
                break;
            }
            default:
                printf("Option inconnue.\n");
                break;
        }
    }

    freeGrid(grid);
    return EXIT_SUCCESS;
}

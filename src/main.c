/*
 * Game of Life — programme principal
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "grid.h"
#include "rules.h"
#include "display.h"
#include "file.h"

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
            case 3: {
                char name[128];
                int status = askString("Nom de la sauvegarde : ", name, sizeof(name));
                if (status < 0) {
                    option = 0;
                    break;
                }
                if (status > 0) {
                    printf("Erreur : nom de sauvegarde trop long.\n");
                    break;
                }
                if (name[0] == '\0' || strchr(name, '/') != NULL || strchr(name, '\\') != NULL) {
                    printf("Erreur : nom de sauvegarde invalide.\n");
                    break;
                }

                char path[256];
                snprintf(path, sizeof(path), "saves/%s.txt", name);
                if (saveToFile(path, grid) == 0) {
                    printf("Grille sauvegardée dans \"%s\".\n", path);
                } else {
                    fprintf(stderr, "Erreur : impossible de sauvegarder dans \"%s\".\n", path);
                }
                break;
            }
            case 4: {
                char path[256];
                int status = askString("Chemin du fichier : ", path, sizeof(path));
                if (status < 0) {
                    option = 0;
                    break;
                }
                if (status > 0) {
                    printf("Erreur : chemin de fichier trop long.\n");
                    break;
                }
                if (path[0] == '\0') {
                    printf("Erreur : chemin de fichier invalide.\n");
                    break;
                }

                Cell **loaded = loadFromFile(path);
                if (loaded == NULL) {
                    printf("La grille courante est conservée.\n");
                } else {
                    freeGrid(grid);
                    grid = loaded;
                    generation = 0;
                    printf("Grille chargée depuis \"%s\".\n", path);
                    printGrid(grid, generation);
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

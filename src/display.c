/*
 * Game of Life — affichage et saisies
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "display.h"

void printGrid(Cell **grid, int generation)
{
    printf("\n=== Génération %d ===\n", generation);
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%c ", grid[i][j].status == ALIVE ? SYMBOL_ALIVE : SYMBOL_DEAD);
        }
        printf("\n");
    }
}

void printMenu(void)
{
    printf("\n");
    printf("1 - Génération suivante\n");
    printf("3 - Sauvegarder la grille\n");
    printf("4 - Charger une grille\n");
    printf("0 - Quitter\n");
}

int askInt(const char *question)
{
    char buffer[64];
    char *end;

    while (1) {
        printf("%s", question);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            /* Fin de l'entrée (Ctrl+D) : on considère que l'utilisateur quitte */
            return 0;
        }
        buffer[strcspn(buffer, "\n")] = '\0';

        long value = strtol(buffer, &end, 10);
        if (end != buffer && *end == '\0') {
            return (int) value;
        }
        printf("Saisie invalide, veuillez entrer un nombre.\n");
    }
}

int askString(const char *question, char *buffer, size_t size)
{
    if (buffer == NULL || size == 0) {
        return -1;
    }

    printf("%s", question);
    if (fgets(buffer, (int) size, stdin) == NULL) {
        return -1;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        return 0;
    }

    /* Si la ligne ne se termine pas par '\n', on vide le reste du tampon */
    int ch;
    int truncated = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        truncated = 1;
    }
    if (truncated) {
        buffer[0] = '\0';
        return 1;
    }
    return 0;
}

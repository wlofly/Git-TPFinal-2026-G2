/*
 * Game of Life — sauvegarde et chargement de grilles
 */

#include <ctype.h>
#include <stdio.h>
#include "file.h"

static int consumeLineEnd(FILE *file, int row, const char *path)
{
    int end = fgetc(file);
    if (end == '\r') {
        end = fgetc(file);
        if (end != '\n') {
            fprintf(stderr, "Erreur : fin de ligne invalide (ligne %d) dans \"%s\".\n",
                    row + 1, path);
            return -1;
        }
    }

    if (row < GRID_SIZE - 1) {
        if (end != '\n') {
            fprintf(stderr, "Erreur : taille de grille invalide dans \"%s\" "
                            "(%dx%d attendu).\n", path, GRID_SIZE, GRID_SIZE);
            return -1;
        }
        return 0;
    }

    if (end == '\n') {
        if (fgetc(file) != EOF) {
            fprintf(stderr, "Erreur : le fichier \"%s\" contient trop de lignes "
                            "(%d attendues).\n", path, GRID_SIZE);
            return -1;
        }
        return 0;
    }

    if (end != EOF) {
        fprintf(stderr, "Erreur : taille de grille invalide dans \"%s\" "
                        "(%dx%d attendu).\n", path, GRID_SIZE, GRID_SIZE);
        return -1;
    }
    return 0;
}

int saveToFile(const char *path, Cell **grid)
{
    if (path == NULL || grid == NULL) {
        return -1;
    }

    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return -1;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        if (grid[i] == NULL) {
            fclose(file);
            return -1;
        }
        for (int j = 0; j < GRID_SIZE; j++) {
            char c = (grid[i][j].status == ALIVE) ? 'X' : '.';
            if (fputc(c, file) == EOF) {
                fclose(file);
                return -1;
            }
        }
        if (fputc('\n', file) == EOF) {
            fclose(file);
            return -1;
        }
    }

    if (fclose(file) != 0) {
        return -1;
    }
    return 0;
}

Cell **loadFromFile(const char *path)
{
    if (path == NULL || path[0] == '\0') {
        fprintf(stderr, "Erreur : chemin de fichier invalide.\n");
        return NULL;
    }

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        fprintf(stderr, "Erreur : impossible d'ouvrir le fichier \"%s\".\n", path);
        return NULL;
    }

    Cell **grid = createEmptyGrid();
    if (grid == NULL) {
        fprintf(stderr, "Erreur : mémoire insuffisante.\n");
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            int ch = fgetc(file);
            if (ch == EOF || ch == '\n' || ch == '\r') {
                fprintf(stderr, "Erreur : taille de grille invalide dans \"%s\" "
                                "(%dx%d attendu).\n", path, GRID_SIZE, GRID_SIZE);
                goto error;
            }
            if (ch == 'X') {
                grid[i][j].status = ALIVE;
            } else if (ch == '.') {
                grid[i][j].status = DEAD;
            } else {
                if (isprint((unsigned char)ch)) {
                    fprintf(stderr, "Erreur : caractère inconnu '%c' (ligne %d, colonne %d) "
                                    "dans \"%s\".\n", ch, i + 1, j + 1, path);
                } else {
                    fprintf(stderr, "Erreur : caractère invalide (0x%02x, ligne %d, colonne %d) "
                                    "dans \"%s\".\n", (unsigned char)ch, i + 1, j + 1, path);
                }
                goto error;
            }
        }

        if (consumeLineEnd(file, i, path) != 0) {
            goto error;
        }
    }

    fclose(file);
    return grid;

error:
    freeGrid(grid);
    fclose(file);
    return NULL;
}

#ifndef FILE_H
#define FILE_H

#include "grid.h"

/*
 * Sauvegarde la grille dans le fichier `path` (GRID_SIZE lignes de GRID_SIZE
 * caractères : 'X' pour une cellule vivante, '.' pour une cellule morte, sans espace).
 * Retourne 0 si OK, -1 en cas d'erreur.
 */
int saveToFile(const char *path, Cell **grid);

/*
 * Charge une grille depuis le fichier `path` au format GRID_SIZE x GRID_SIZE.
 * Alloue une nouvelle grille ; la libération de l'ancienne incombe à l'appelant.
 * Retourne NULL si le fichier est introuvable, invalide ou en cas d'erreur mémoire.
 */
Cell **loadFromFile(const char *path);

#endif

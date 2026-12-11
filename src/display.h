#ifndef DISPLAY_H
#define DISPLAY_H

#include <stddef.h>
#include "grid.h"

#define SYMBOL_ALIVE 'X'
#define SYMBOL_DEAD  '.'

/* Affiche le numéro de génération puis la grille. */
void printGrid(Cell **grid, int generation);

/* Affiche le menu principal. */
void printMenu(void);

/* Pose une question et lit un entier au clavier (redemande tant que la saisie est invalide). */
int askInt(const char *question);

/*
 * Pose une question et lit une ligne au clavier dans `buffer` (sans '\n').
 * Retourne 0 si OK, 1 si la saisie dépasse `size - 1` caractères, -1 en cas d'EOF.
 */
int askString(const char *question, char *buffer, size_t size);

#endif

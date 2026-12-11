#ifndef SETTINGS_H
#define SETTINGS_H

#include "grid.h"

typedef struct {
    char aliveSymbol;
    char deadSymbol;
    int  density;
    int  toroidal;
} Settings;

Settings *getSettings(void);
void showSettingsMenu(Cell ***grid, int *generation);

#endif
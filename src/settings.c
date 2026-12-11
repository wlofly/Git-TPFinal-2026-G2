#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "settings.h"

Settings *getSettings(void)
{
    static Settings settings = { 'X', '.', 50, 0 };
    return &settings;
}

static int readInt(const char *question)
{
    char buffer[64];
    char *end;

    while (1) {
        printf("%s", question);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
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

static char readChar(const char *question)
{
    char buffer[64];

    while (1) {
        printf("%s", question);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return '?';
        }
        if (buffer[0] != '\n' && buffer[0] != ' ' && buffer[0] != '\0') {
            return buffer[0];
        }
        printf("Saisie invalide, veuillez entrer un caractère.\n");
    }
}

void showSettingsMenu(Cell ***grid, int *generation)
{
    Settings *s = getSettings();
    int choice = -1;

    while (choice != 0) {
        printf("\n");
        printf("1 - Changer les symboles\n");
        printf("2 - Nouvelle grille aléatoire (densité au choix)\n");
        printf("3 - Activer / désactiver les bords toriques\n");
        printf("0 - Retour\n");
        choice = readInt("Votre choix : ");

        switch (choice) {
            case 1:
                s->aliveSymbol = readChar("Symbole des cellules vivantes : ");
                s->deadSymbol  = readChar("Symbole des cellules mortes : ");
                break;
            case 2: {
                int density = readInt("Densité (0 à 100) : ");
                while (density < 0 || density > 100) {
                    density = readInt("Entre 0 et 100 svp : ");
                }
                Cell **newGrid = createRandomGridDensity(density);
                if (newGrid == NULL) {
                    fprintf(stderr, "Erreur : mémoire insuffisante.\n");
                    break;
                }
                freeGrid(*grid);
                *grid = newGrid;
                *generation = 0;
                s->density = density;
                printf("Nouvelle grille générée (%d %%).\n", density);
                break;
            }
            case 3:
                s->toroidal = !s->toroidal;
                printf("Bords toriques : %s\n", s->toroidal ? "activés" : "désactivés");
                break;
            case 0:
                break;
            default:
                printf("Option inconnue.\n");
                break;
        }
    }
}
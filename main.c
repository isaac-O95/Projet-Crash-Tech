#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Erreur : nombre d'arguments incorrect.\n");
        printf("Utilisation : ./crashTech YEAR_DATA data.csv\n");
        return 1;
    }
   if (strcmp(argv[1], "YEAR_DATA") == 0) {

        YearStats tab[20];

        initialiserTableau(tab);

        lireFichier(tab, argv[2]);

        afficherMenu(tab);
    }
    else {
        printf("Erreur : mode inconnu.\n");
        return 1;
    }

    return 0;
}

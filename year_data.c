#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"

void initialiserTableau(YearStats tab[]) {
    int i;
 for (i = 0; i < 20; i++) {
        tab[i].nbAccidents = 0;
        tab[i].severite.indemnes = 0;
        tab[i].severite.morts = 0;
        tab[i].severite.blessesGraves = 0;
        tab[i].severite.blessesLegers = 0;
        tab[i].severite.inconnus = 0;
 }
}

void ajouterSeverite(StatsSeverite *stats, int severite) {

    if (severite == 1) {
        stats->indemnes++;
    }
    else if (severite == 2) {
        stats->morts++;
    }
    else if (severite == 3) {
        stats->blessesGraves++;
    }
    else if (severite == 4) {
        stats->blessesLegers++;
    }
    else {
        stats->inconnus++;
    }
}

void afficherStatistiques(YearStats tab[], int annee) {
      if (annee < 2005 || annee > 2024) {
        printf("Erreur : Pas de données pour cette année.\n");
        return;
    }

 printf("\n===== STATISTIQUES %d =====\n", annee);
    printf("Nombre d'accidents : %d\n", tab[i].nbAccidents);

    printf("indemnes : %d\n", tab;[i].severite.indemnes);

    printf("Morts : %d\n", tab[i].severite.morts);

    printf("blessesGraves: %d\n", tab[i].severite.blessesGrave);

    printf("blessesLegers: %d\n", tab[i].severite.blessesLegers);

    printf("inconnus: %d\n", tab[i].severite.inconnus);
}

void compterAccident(YearStats *stats,char accidentsVus[],int identifiant, int taille)
if (identifiant < 0 || identifiant >= taille) {
    printf("Erreur : identifiant invalide.\n");
    exit(1);
}
 if (accidentsVus[identifiant] == 0) {

        stats->nbAccidents++;

        accidentsVus[identifiant] = 1;
    }
}

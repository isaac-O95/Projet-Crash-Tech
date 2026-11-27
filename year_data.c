#include <stdio.h>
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

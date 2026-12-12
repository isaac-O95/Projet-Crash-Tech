#ifndef YEAR_DATA_H
#define YEAR_DATA_H

typedef struct {
    int indemnes;
    int morts;
    int blessesGraves;
    int blessesLegers;
    int inconnus;
} StatsSeverite;

typedef struct {
    int nbAccidents;
    StatsSeverite severite;
} YearStats;

void initialiserTableau(YearStats tab[]);

void ajouterSeverite(StatsSeverite *stats, int severite);

void afficherStatistiques(YearStats tab[], int annee);

void compterAccident(YearStats *stats, char accidentsVus[],
                     int identifiant, int taille);

void lireFichier(YearStats tab[], char *nomFichier);

void afficherMenu(YearStats tab[]);

#endif

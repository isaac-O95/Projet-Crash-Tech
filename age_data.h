#ifndef AGE_DATA_H
#define AGE_DATA_H

#define NB_TYPES 4
#define NB_GENRES 3
#define TOUS -1

typedef enum {
    MODE_AFFICHAGE_TYPE_USAGER = 1,
    MODE_AFFICHAGE_GENRE
} ModeAffichageAge;

typedef struct MaillonAge {
    int age;
    int nb_victimes[NB_TYPES][NB_GENRES];
    struct MaillonAge *suivant;
} MaillonAge;

MaillonAge *trouverOuAjouterAge(MaillonAge **tete, int age);
MaillonAge *lireFichierAge(char *nomFichier, int *nbIgnorees);
int compterVictimes(MaillonAge *maillon, int type, int genre);
void afficherParType(MaillonAge *tete, int filtreGenre);
void afficherParGenre(MaillonAge *tete, int filtreType);
int lireChoix(int min, int max);
void menuAge(MaillonAge *tete);
void libererListeAge(MaillonAge *tete);
void modeAgeData(char *nomFichier);

#endif

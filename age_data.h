#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdint.h>

/* type d'usager : 0 = non renseigne, 1 = conducteur, 2 = passager, 3 = pieton */
#define NB_TYPES 4
/* genre : 0 = non releve, 1 = homme, 2 = femme */
#define NB_GENRES 3

/* pour les filtres : -1 veut dire qu'on garde tout le monde */
#define TOUS -1

typedef enum {
    MODE_AFFICHAGE_TYPE_USAGER = 1,
    MODE_AFFICHAGE_GENRE
} ModeAffichageAge;

/* un maillon = un age
   nb_victimes[type][genre] = nombre de victimes de cet age pour ce type et ce genre
   on garde les deux ensemble pour pouvoir combiner les filtres
   (par exemple les femmes pietonnes) */
typedef struct MaillonAge {
    uint8_t age;
    uint32_t nb_victimes[NB_TYPES][NB_GENRES];
    struct MaillonAge *suivant;
} MaillonAge;

MaillonAge *trouverOuAjouterAge(MaillonAge **tete, uint8_t age);
MaillonAge *lireFichierAge(char *nomFichier, uint32_t *nbIgnorees);
uint32_t compterVictimes(MaillonAge *maillon, int type, int genre);
void afficherParType(MaillonAge *tete, int filtreGenre);
void afficherParGenre(MaillonAge *tete, int filtreType);
int lireChoix(int min, int max);
void menuAge(MaillonAge *tete);
void libererListeAge(MaillonAge *tete);
void modeAgeData(char *nomFichier);

#endif

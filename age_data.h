#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdio.h>
#include <stding.h>

typedef enum{
  MODE_AFFICHAGE_TYPE_USAGER = 1;
  MODE_AFFICHAGE_GENRE;
} ModeAffichageAge;

typedef struct MaillonAge{
  uint8_t age;
  uint32_t totale;

  uint32_t nb_conducteurs;
  uint32_t nb_paddagers;
  uint32_t nb_pietons;
  uint32_t nb_autres_types;

  uint32_t nb_hommes;
  uint32_t nb_femmes;
  uint32_t nb_autres_genres;

  struct MaillonAge *suivant;
} MaillonAge;

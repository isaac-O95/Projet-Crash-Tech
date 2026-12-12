#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "avl.h"

long long calculerCle(int annee, int identifiant);

Vehicule *trouverOuAjouterVehicule(Vehicule **tete,
                                 int identifiant, int trajet);

void ajouterVictime(Vehicule *vehicule, int age,
                    int genre, int severite, int typeUsager);

pArbre lireFichierCrash(char *nomFichier);

void afficherAccident(pArbre accident);

void menuCrash(pArbre a);

void libererVictimes(Victime *tete);

void libererVehicules(Vehicule *tete);

void libererAVL(pArbre a);

void modeCrashData(char *nomFichier);

#endif

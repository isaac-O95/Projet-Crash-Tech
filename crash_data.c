#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"

long long calculerCle(int annee, int identifiant) {

    long long cle;

    cle = annee * 100000000LL + identifiant;

    return cle;
}
Vehicule *trouverOuAjouterVehicule(Vehicule **tete,
                                 int identifiant, int trajet) {

    Vehicule *courant = *tete;
    Vehicule *

    while (courant != NULL) {

        if (courant->identifiant == identifiant) {
            return courant;
        }

        courant = courant->suivant;
    }

 Vehicule *nouveau = malloc(sizeof(Vehicule));

    if (nouveau == NULL) {
        printf("Erreur : allocation impossible.\n");
        exit(1);
    }

    nouveau->identifiant = identifiant;
    nouveau->trajet = trajet;
    nouveau->victimes = NULL;

    nouveau->suivant = *tete;
    *tete = nouveau;

    return nouveau;
}

void ajouterVictime(Vehicule *vehicule, int age,
                    int genre, int severite, int typeUsager) {

    Victime *nouveau = malloc(sizeof(Victime));

    if (nouveau == NULL) {
        printf("Erreur : allocation impossible.\n");
        exit(1);
    }

    nouveau->age = age;
    nouveau->genre = genre;
    nouveau->severite = severite;
    nouveau->typeUsager = typeUsager;

    nouveau->suivant = vehicule->victimes;
    vehicule->victimes = nouveau;
}

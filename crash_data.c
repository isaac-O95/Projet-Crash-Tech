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
    Vehicule *nouveau;

    while (courant != NULL) {

        if (courant->identifiant == identifiant) {
            return courant;
        }

        courant = courant->suivant;
    }

    nouveau = malloc(sizeof(Vehicule));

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

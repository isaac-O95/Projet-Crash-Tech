#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
// Initialise les statistiques des 20 années à 0 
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

// Augmente le compteur de la severité selon la victime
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

// Affiche les statistiques de l'année choisie
void afficherStatistiques(YearStats tab[], int annee) {
      if (annee < 2005 || annee > 2024) {
        printf("Erreur : Pas de données pour cette année.\n");
        return;
    }
  // Conversion de l'annee en indice du tableau
    int i = annee - 2005;
 printf("\n===== STATISTIQUES %d =====\n", annee);
    printf("Nombre d'accidents : %d\n", tab[i].nbAccidents);

    printf("indemnes : %d\n", tab[i].severite.indemnes);

    printf("Morts : %d\n", tab[i].severite.morts);

    printf("blessesGraves: %d\n", tab[i].severite.blessesGraves);

    printf("blessesLegers: %d\n", tab[i].severite.blessesLegers);

    printf("inconnus: %d\n", tab[i].severite.inconnus);
}

// Compte chaque accident 
void compterAccident(YearStats *stats,char accidentsVus[],int identifiant, int taille){
if (identifiant < 0 || identifiant >= taille) {
    printf("Erreur : identifiant invalide.\n");
    exit(1);
}
// verifie si l'accident a deja été compté 
    if (accidentsVus[identifiant] == 0) {

        stats->nbAccidents++;

        accidentsVus[identifiant] = 1;
    }
}
// Lit le fichier CSV et calcule les statistiques par annee
void lireFichier(YearStats tab[], char *nomFichier) {

    FILE *fichier;
    char entete[256];

    int annee, identifiant, vehicule, place, usager;
    int severite, genre, naissance, trajet;
    int indice, i, passage, lecture;

    int taille[20];

// Initialisation des tailles a zero
for (i = 0; i < 20; i++) {
    taille[i] = 0;
}
    char *accidentsVus[20];

    fichier = fopen(nomFichier, "r");

    if (fichier == NULL) {
        printf("Erreur : ouverture impossible.\n");
        exit(1);
    }

    for (passage = 1; passage <= 2; passage++) {
// Lecture de la premiere ligne contenant les noms des colonnes
        if (fgets(entete, 256, fichier) == NULL) {
            printf("Erreur : entete illisible.\n");
            exit(1);
        }
  // Lecture des neuf colonnes du fichier CSV
        while ((lecture = fscanf(fichier,
                "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                &annee, &identifiant, &vehicule,
                &place, &usager, &severite,
                &genre, &naissance, &trajet)) != EOF) {
            // Verification de la validite des donnees
            if (lecture != 9 || annee < 2005 ||
                annee > 2024 || identifiant < 0 ||
                identifiant > 99999999) {
                printf("Erreur : donnees invalides.\n");
                exit(1);
            }
// Conversion de l'annee en indice du tableau
            indice = annee - 2005;

            if (passage == 1) {
 // Recherche du plus grand identifiant pour chaque annee
                if (identifiant >= taille[indice]) {
                    taille[indice] = identifiant + 1;
                }
            }

            else {

                ajouterSeverite(&tab[indice].severite,
                                severite);

                compterAccident(&tab[indice],
                                accidentsVus[indice],
                                identifiant,
                                taille[indice]);
            }
        }

        if (passage == 1) {

            for (i = 0; i < 20; i++) {

                if (taille[i] == 0) {
                    taille[i] = 1;
                }

                accidentsVus[i] = calloc(taille[i],
                                         sizeof(char));

                if (accidentsVus[i] == NULL) {
                    printf("Erreur : allocation impossible.\n");
                    exit(1);
                }
            }

            rewind(fichier);
        }
    }

    for (i = 0; i < 20; i++) {
        free(accidentsVus[i]);
    }

    fclose(fichier);
}

void afficherMenu(YearStats tab[]) {
    int annee = -1;
 // Le menu reste actif tant que l'utilisateur ne saisit pas 0
    while (annee != 0) {

        printf("\n===== YEAR DATA =====\n");
        printf("Choisir une annee entre 2005 et 2024.\n");
        printf("0 pour quitter.\n");
        printf("Votre choix : ");
// Verification de la saisie
        if (scanf("%d", &annee) != 1) {
            printf("Erreur : saisie invalide.\n");
            exit(1);
        }

        if (annee == 0) {
            printf("Fin du programme.\n");
        }
             // Affichage des statistiques si l'annee est valide
        else if (annee >= 2005 && annee <= 2024) {
            afficherStatistiques(tab, annee);
        }
        else {
            printf("Erreur : annee invalide.\n");
        }
    }
}


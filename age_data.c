#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"

#define AGE_MAX 120
#define LARGEUR_BARRE 15

char *nomsTypes[NB_TYPES] = {"non renseigne", "conducteurs", "passagers", "pietons"};
char *nomsGenres[NB_GENRES] = {"non releve", "hommes", "femmes"};

MaillonAge *trouverOuAjouterAge(MaillonAge **tete, int age) {
    MaillonAge *precedent = NULL;
    MaillonAge *courant = *tete;
    MaillonAge *nouveau;

    while (courant != NULL && courant->age > age) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant != NULL && courant->age == age) {
        return courant;
    }

    nouveau = calloc(1, sizeof(MaillonAge));
    if (nouveau == NULL) {
        printf("Erreur : allocation impossible.\n");
        exit(1);
    }
    nouveau->age = age;
    nouveau->suivant = courant;

    if (precedent == NULL) {
        *tete = nouveau;
    }
    else {
        precedent->suivant = nouveau;
    }

    return nouveau;
}

MaillonAge *lireFichierAge(char *nomFichier, int *nbIgnorees) {
    FILE *fichier;
    char entete[256];
    MaillonAge *tete = NULL;
    MaillonAge *maillon;

    int annee, identifiant, vehicule, place, usager;
    int severite, genre, naissance, trajet;
    int lecture, age;
    int ligne = 1;

    *nbIgnorees = 0;

    fichier = fopen(nomFichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s.\n", nomFichier);
        exit(1);
    }

    if (fgets(entete, 256, fichier) == NULL) {
        printf("Erreur : le fichier est vide.\n");
        exit(1);
    }

    while ((lecture = fscanf(fichier, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
                             &annee, &identifiant, &vehicule,
                             &place, &usager, &severite,
                             &genre, &naissance, &trajet)) != EOF) {
        ligne++;

        if (lecture != 9) {
            printf("Erreur : la ligne %d du fichier est mal formee.\n", ligne);
            exit(1);
        }

        age = annee - naissance;

        if (age < 0 || age > AGE_MAX) {
            (*nbIgnorees)++;
        }
        else {
            if (usager < 1 || usager > 3) {
                usager = 0;
            }
            if (genre < 1 || genre > 2) {
                genre = 0;
            }

            maillon = trouverOuAjouterAge(&tete, age);
            maillon->nb_victimes[usager][genre]++;
        }
    }

    fclose(fichier);

    if (tete == NULL) {
        printf("Erreur : aucune victime avec un age valide dans le fichier.\n");
        exit(1);
    }

    return tete;
}

int compterVictimes(MaillonAge *maillon, int type, int genre) {

    int total = 0;
    int i, j;

    // Aucun filtre
    if (type == TOUS && genre == TOUS) {

        for (i = 0; i < NB_TYPES; i++) {
            for (j = 0; j < NB_GENRES; j++) {

                total = total + maillon->nb_victimes[i][j];
            }
        }
    }

    // Filtre uniquement par genre
    else if (type == TOUS) {

        for (i = 0; i < NB_TYPES; i++) {

            total = total + maillon->nb_victimes[i][genre];
        }
    }

    // Filtre uniquement par type
    else if (genre == TOUS) {

        for (j = 0; j < NB_GENRES; j++) {

            total = total + maillon->nb_victimes[type][j];
        }
    }

    // Filtre par type et par genre
    else {

        total = maillon->nb_victimes[type][genre];
    }

    return total;
}

// Affiche une barre de caracteres pour la pyramide des ages
void afficherBarre(int longueur) {

    int i;

    for (i = 0; i < longueur; i++) {
        printf("#");
    }
}

void afficherEspaces(int nombre) {
    int i;
    for (i = 0; i < nombre; i++) {
        printf(" ");
    }
}

void afficherParType(MaillonAge *tete, int filtreGenre) {
    MaillonAge *courant;
    int total = 0;
    int nbNonRenseigne = 0;
    double pourcentage, pourcentageMax = 0;
    int t;

    courant = tete;
    while (courant != NULL) {
        total = total + compterVictimes(courant, TOUS, filtreGenre);
        nbNonRenseigne = nbNonRenseigne + compterVictimes(courant, 0, filtreGenre);
        courant = courant->suivant;
    }

    if (total == 0) {
        printf("\nAucune victime pour ce filtre.\n");
        return;
    }

    courant = tete;
    while (courant != NULL) {
        pourcentage = 100.0 * compterVictimes(courant, TOUS, filtreGenre) / total;
        if (pourcentage > pourcentageMax) {
            pourcentageMax = pourcentage;
        }
        courant = courant->suivant;
    }

    printf("\n===== PYRAMIDE DES AGES PAR TYPE D'USAGER");
    if (filtreGenre != TOUS) {
        printf(" (%s)", nomsGenres[filtreGenre]);
    }
    printf(" =====\n\n");
    printf(" Age | Conducteurs | Passagers | Pietons |  Total\n");

    courant = tete;
    while (courant != NULL) {
        if (compterVictimes(courant, TOUS, filtreGenre) == 0) {
            courant = courant->suivant;
            continue;
        }

        printf(" %3d |", courant->age);
        for (t = 1; t < NB_TYPES; t++) {
            pourcentage = 100.0 * compterVictimes(courant, t, filtreGenre) / total;
            if (t == 1) {
                printf("    %6.2f %% |", pourcentage);
            }
            else if (t == 2) {
                printf("  %6.2f %% |", pourcentage);
            }
            else {
                printf("%6.2f %% |", pourcentage);
            }
        }
        pourcentage = 100.0 * compterVictimes(courant, TOUS, filtreGenre) / total;
        printf(" %6.2f %% ", pourcentage);
        afficherBarre((int)(pourcentage * LARGEUR_BARRE / pourcentageMax));
        printf("\n");
        courant = courant->suivant;
    }

    printf("\nTotal : %d victimes\n", total);
    if (nbNonRenseigne > 0) {
        printf("Type d'usager non renseigne : %d victimes (compte dans le total)\n", nbNonRenseigne);
    }
}

void afficherParGenre(MaillonAge *tete, int filtreType) {
    MaillonAge *courant;
    int total = 0;
    int nbNonReleve = 0;
    double pourcentageHommes, pourcentageFemmes, pourcentageMax = 0;
    int barreHommes, barreFemmes;

    courant = tete;
    while (courant != NULL) {
        total = total + compterVictimes(courant, filtreType, TOUS);
        nbNonReleve = nbNonReleve + compterVictimes(courant, filtreType, 0);
        courant = courant->suivant;
    }

    if (total == 0) {
        printf("\nAucune victime pour ce filtre.\n");
        return;
    }

    courant = tete;
    while (courant != NULL) {
        pourcentageHommes = 100.0 * compterVictimes(courant, filtreType, 1) / total;
        pourcentageFemmes = 100.0 * compterVictimes(courant, filtreType, 2) / total;
        if (pourcentageHommes > pourcentageMax) {
            pourcentageMax = pourcentageHommes;
        }
        if (pourcentageFemmes > pourcentageMax) {
            pourcentageMax = pourcentageFemmes;
        }
        courant = courant->suivant;
    }

    printf("\n===== PYRAMIDE DES AGES PAR GENRE");
    if (filtreType != TOUS) {
        printf(" (%s)", nomsTypes[filtreType]);
    }
    printf(" =====\n\n");

    afficherEspaces(LARGEUR_BARRE + 3);
    printf("Hommes | Age | Femmes\n");

    courant = tete;
    while (courant != NULL) {
        if (compterVictimes(courant, filtreType, TOUS) == 0) {
            courant = courant->suivant;
            continue;
        }

        pourcentageHommes = 100.0 * compterVictimes(courant, filtreType, 1) / total;
        pourcentageFemmes = 100.0 * compterVictimes(courant, filtreType, 2) / total;
       
        if (pourcentageMax == 0) {

    barreHommes = 0;
    barreFemmes = 0;
}
else {

    barreHommes = (int)(pourcentageHommes * LARGEUR_BARRE / pourcentageMax);

    barreFemmes = (int)(pourcentageFemmes * LARGEUR_BARRE / pourcentageMax);
}

        printf("%6.2f %% ", pourcentageHommes);
        afficherEspaces(LARGEUR_BARRE - barreHommes);
        afficherBarre(barreHommes);

        printf(" | %3d | ", courant->age);

        afficherBarre(barreFemmes);
        afficherEspaces(LARGEUR_BARRE - barreFemmes);
        printf(" %6.2f %%\n", pourcentageFemmes);

        courant = courant->suivant;
    }

    printf("\nTotal : %d victimes\n", total);
    if (nbNonReleve > 0) {
        printf("Genre non releve : %d victimes (compte dans le total)\n", nbNonReleve);
    }
}

int lireChoix(int min, int max) {
    int choix, lecture, c;

    lecture = scanf("%d", &choix);
    while (lecture != 1 || choix < min || choix > max) {
        if (lecture == EOF) {
            printf("\nErreur : fin de la saisie.\n");
            exit(1);
        }

        c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
        printf("Choix invalide, recommencez (entre %d et %d) : ", min, max);
        lecture = scanf("%d", &choix);
    }

    return choix;
}

void afficherParFiltres(MaillonAge *tete, int type, int genre) {

    MaillonAge *courant;
    int total = 0;
    int nombre;
    double pourcentage;

    courant = tete;

    while (courant != NULL) {

        total = total + compterVictimes(courant, type, genre);

        courant = courant->suivant;
    }

    if (total == 0) {
        printf("Aucune victime pour ces filtres.\n");
        return;
    }

    printf("\n===== PYRAMIDE DES AGES FILTREE =====\n");

    courant = tete;

    while (courant != NULL) {

        nombre = compterVictimes(courant, type, genre);

        if (nombre > 0) {

            pourcentage = 100.0 * nombre / total;

            printf("%3d ans | %6.2f %% | ",
                   courant->age, pourcentage);

            afficherBarre((int)(pourcentage));

            printf("\n");
        }

        courant = courant->suivant;
    }

    printf("\nTotal : %d victimes\n", total);
}
void menuAge(MaillonAge *tete) {
    int choix = -1;
    int filtre;

    while (choix != 0) {
        printf("\n===== AGE DATA =====\n");
        printf("1. Pyramide des ages par type d'usager\n");
        printf("2. Pyramide des ages par genre\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
        choix = lireChoix(0, 2);

        if (choix == MODE_AFFICHAGE_TYPE_USAGER) {
            printf("\nAfficher seulement un genre ?\n");
            printf("0. Tous\n");
            printf("1. Hommes\n");
            printf("2. Femmes\n");
            printf("Votre choix : ");
            filtre = lireChoix(0, 2);
            if (filtre == 0) {
                filtre = TOUS;
            }
            afficherParType(tete, filtre);
        }
        else if (choix == MODE_AFFICHAGE_GENRE) {
            printf("\nAfficher seulement un type d'usager ?\n");
            printf("0. Tous\n");
            printf("1. Conducteurs\n");
            printf("2. Passagers\n");
            printf("3. Pietons\n");
            printf("Votre choix : ");
            filtre = lireChoix(0, 3);
            if (filtre == 0) {
                filtre = TOUS;
            }
            afficherParGenre(tete, filtre);
        }
    }

    printf("Fin du programme.\n");
}

void libererListeAge(MaillonAge *tete) {
    MaillonAge *suivant;

    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

void modeAgeData(char *nomFichier) {
    MaillonAge *tete;
    int nbIgnorees;

    printf("Lecture du fichier en cours...\n");
    tete = lireFichierAge(nomFichier, &nbIgnorees);

    if (nbIgnorees > 0) {
        printf("%d victimes ignorees (annee de naissance absente ou incoherente).\n", nbIgnorees);
    }

    menuAge(tete);
    libererListeAge(tete);
}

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

// Affiche des espaces pour aligner les barres de la pyramide
void afficherEspaces(int nombre) {
    int i;
    for (i = 0; i < nombre; i++) {
        printf(" ");
    }
}

// Affiche les statistiques par age et par type d'usager
void afficherParType(MaillonAge *tete, int filtreGenre) {

    MaillonAge *courant;

    int total = 0;
    int maximum = 0;
    int nbNonRenseigne = 0;
    int nombre;

    double conducteurs;
    double passagers;
    double pietons;
    double pourcentageTotal;

    int longueur;

    // Calcul du nombre total de victimes selon le filtre
    courant = tete;

    while (courant != NULL) {

        nombre = compterVictimes(courant, TOUS, filtreGenre);
        total = total + nombre;

        // Recherche du nombre maximal pour un age
        if (nombre > maximum) {
            maximum = nombre;
        }

        nbNonRenseigne = nbNonRenseigne
                       + compterVictimes(courant, 0, filtreGenre);

        courant = courant->suivant;
    }

    // Verification pour eviter une division par zero
    if (total == 0) {
        printf("Aucune victime pour ce filtre.\n");
        return;
    }

    printf("\n===== PYRAMIDE DES AGES PAR TYPE =====\n");

    if (filtreGenre == 1) {
        printf("Filtre : Hommes\n");
    }
    else if (filtreGenre == 2) {
        printf("Filtre : Femmes\n");
    }
    else {
        printf("Filtre : Tous les genres\n");
    }

    printf("\nAge | Conducteurs | Passagers | Pietons | Total\n");

    // Parcours des ages pour calculer les pourcentages
    courant = tete;

    while (courant != NULL) {

        nombre = compterVictimes(courant, TOUS, filtreGenre);

        if (nombre > 0) {

            conducteurs = 100.0 * compterVictimes(courant, 1, filtreGenre) / total;

            passagers = 100.0 * compterVictimes(courant, 2, filtreGenre) / total;

            pietons = 100.0 * compterVictimes(courant, 3, filtreGenre) / total;

            pourcentageTotal = 100.0 * nombre / total;

            printf("%3d | %9.2f %% | %7.2f %% | %5.2f %% | %5.2f %% ",
                   courant->age, conducteurs, passagers,
                   pietons, pourcentageTotal);

            // Calcul de la longueur de la barre
            longueur = (int)(1.0 * nombre * LARGEUR_BARRE / maximum);

            afficherBarre(longueur);

            printf("\n");
        }

        courant = courant->suivant;
    }

    printf("\nTotal : %d victimes\n", total);

    if (nbNonRenseigne > 0) {
        printf("Type d'usager non renseigne : %d victimes\n",
               nbNonRenseigne);
    }
}

// Affiche la pyramide des ages par genre
void afficherParGenre(MaillonAge *tete, int filtreType) {

    MaillonAge *courant;

    int total = 0;
    int maximum = 0;
    int hommes, femmes;
    int nbNonReleve = 0;

    double pourcentageHommes;
    double pourcentageFemmes;

    int barreHommes;
    int barreFemmes;

    // Calcul du nombre total de victimes selon le filtre
    courant = tete;

    while (courant != NULL) {

        total = total + compterVictimes(courant, filtreType, TOUS);

        // Maximum commun aux deux cotes de la pyramide
        hommes = compterVictimes(courant, filtreType, 1);
        femmes = compterVictimes(courant, filtreType, 2);

        if (hommes > maximum) {
            maximum = hommes;
        }
        if (femmes > maximum) {
            maximum = femmes;
        }

        nbNonReleve = nbNonReleve
                    + compterVictimes(courant, filtreType, 0);

        courant = courant->suivant;
    }

    // Evite une division par zero
    if (total == 0) {
        printf("Aucune victime pour ce filtre.\n");
        return;
    }

    printf("\n===== PYRAMIDE DES AGES PAR GENRE =====\n");

    // Affichage du filtre selectionne
    if (filtreType == 1) {
        printf("Filtre : Conducteurs\n");
    }
    else if (filtreType == 2) {
        printf("Filtre : Passagers\n");
    }
    else if (filtreType == 3) {
        printf("Filtre : Pietons\n");
    }
    else {
        printf("Filtre : Tous les usagers\n");
    }

    printf("\n");

    afficherEspaces(LARGEUR_BARRE + 3);
    printf("Hommes | Age | Femmes\n");

    // Parcours de la liste des ages
    courant = tete;

    while (courant != NULL) {

        if (compterVictimes(courant, filtreType, TOUS) > 0) {

            // Calcul des pourcentages
            pourcentageHommes = 100.0 *
                compterVictimes(courant, filtreType, 1) / total;

            pourcentageFemmes = 100.0 *
                compterVictimes(courant, filtreType, 2) / total;

            // Calcul des barres avec une echelle commune
            barreHommes = 0;
            barreFemmes = 0;

            if (maximum > 0) {
                barreHommes = (int)(1.0 * compterVictimes(courant, filtreType, 1) * LARGEUR_BARRE / maximum);
                barreFemmes = (int)(1.0 * compterVictimes(courant, filtreType, 2) * LARGEUR_BARRE / maximum);
            }

            // Affichage des hommes a gauche
            printf("%6.2f %% ", pourcentageHommes);

            afficherEspaces(LARGEUR_BARRE - barreHommes);

            afficherBarre(barreHommes);

            // Affichage de l'age au centre
            printf(" | %3d | ", courant->age);

            // Affichage des femmes a droite
            afficherBarre(barreFemmes);

            printf(" %6.2f %%\n", pourcentageFemmes);
        }

        courant = courant->suivant;
    }

    printf("\nTotal : %d victimes\n", total);

    if (nbNonReleve > 0) {
        printf("Genre non renseigne : %d victimes\n", nbNonReleve);
    }
}
// Lit et verifie le choix de l'utilisateur
int lireChoix(int min, int max) {

    int choix;

    // Verification de la saisie
    if (scanf("%d", &choix) != 1) {
        printf("Erreur : vous devez saisir un entier.\n");
        exit(1);
    }

    // Verification des limites du choix
    while (choix < min || choix > max) {

        printf("Choix invalide.\n");
        printf("Veuillez saisir un nombre entre %d et %d : ", min, max);

        if (scanf("%d", &choix) != 1) {
            printf("Erreur : vous devez saisir un entier.\n");
            exit(1);
        }
    }

    return choix;
}

// Affiche la repartition des ages selon deux filtres
void afficherParFiltres(MaillonAge *tete, int filtreType, int filtreGenre) {

    MaillonAge *courant;

    int total = 0;
    int maximum = 0;
    int nombre;
    int longueur;
    double pourcentage;

    // Calcul du nombre total de victimes correspondant aux filtres
    courant = tete;

    while (courant != NULL) {

        nombre = compterVictimes(courant, filtreType, filtreGenre);
        total = total + nombre;

        // Recherche du nombre maximal pour un age
        if (nombre > maximum) {
            maximum = nombre;
        }

        courant = courant->suivant;
    }

    // Evite une division par zero
    if (total == 0) {
        printf("Aucune victime pour ces filtres.\n");
        return;
    }

    printf("\n===== PYRAMIDE DES AGES FILTREE =====\n");

    printf("\nAge | Nombre | Pourcentage\n");

    // Parcours de la liste pour afficher les resultats
    courant = tete;

    while (courant != NULL) {

        nombre = compterVictimes(courant, filtreType, filtreGenre);

        if (nombre > 0) {

            pourcentage = 100.0 * nombre / total;

            longueur = (int)(1.0 * nombre * LARGEUR_BARRE / maximum);

            printf("%3d | %6d | %6.2f %% ",
                   courant->age, nombre, pourcentage);

            afficherBarre(longueur);

            printf("\n");
        }

        courant = courant->suivant;
    }

    printf("\nTotal : %d victimes\n", total);
}
// Menu principal du mode AGE_DATA
void menuAge(MaillonAge *tete) {

    int choix = -1;
    int filtreGenre;
    int filtreType;

    while (choix != 0) {

        printf("\n===== AGE_DATA =====\n");
        printf("1. Pyramide des ages par type d'usager\n");
        printf("2. Pyramide des ages par genre\n");
        printf("3. Pyramide avec deux filtres\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        choix = lireChoix(0, 3);

        // Affichage par type d'usager
        if (choix == 1) {

            printf("\nChoisir un genre :\n");
            printf("0. Tous\n");
            printf("1. Hommes\n");
            printf("2. Femmes\n");
            printf("Votre choix : ");

            filtreGenre = lireChoix(0, 2);

            if (filtreGenre == 0) {
                filtreGenre = TOUS;
            }

            afficherParType(tete, filtreGenre);
        }

        // Affichage par genre
        else if (choix == 2) {

            printf("\nChoisir un type d'usager :\n");
            printf("0. Tous\n");
            printf("1. Conducteurs\n");
            printf("2. Passagers\n");
            printf("3. Pietons\n");
            printf("Votre choix : ");

            filtreType = lireChoix(0, 3);

            if (filtreType == 0) {
                filtreType = TOUS;
            }

            afficherParGenre(tete, filtreType);
        }

        // Affichage avec les deux filtres
        else if (choix == 3) {

            printf("\nChoisir un type d'usager :\n");
            printf("0. Tous\n");
            printf("1. Conducteurs\n");
            printf("2. Passagers\n");
            printf("3. Pietons\n");
            printf("Votre choix : ");

            filtreType = lireChoix(0, 3);

            printf("\nChoisir un genre :\n");
            printf("0. Tous\n");
            printf("1. Hommes\n");
            printf("2. Femmes\n");
            printf("Votre choix : ");

            filtreGenre = lireChoix(0, 2);

            // Conversion des choix en valeurs de filtres
            if (filtreType == 0) {
                filtreType = TOUS;
            }

            if (filtreGenre == 0) {
                filtreGenre = TOUS;
            }

            afficherParFiltres(tete, filtreType, filtreGenre);
        }
    }

    printf("Fin du programme.\n");
}

void libererListeAge(MaillonAge *tete) {
    MaillonAge *suivant;

    while (tete != NULL) {
        // Sauvegarde de l'adresse du prochain maillon
        suivant = tete->suivant;
        // Liberation du maillon actuel
        free(tete);
        tete = suivant;
    }
}

void modeAgeData(char *nomFichier) {
    MaillonAge *tete;
    int nbIgnorees;

    printf("Lecture du fichier en cours...\n");
    tete = lireFichierAge(nomFichier, &nbIgnorees);
// Affichage du nombre de victimes ignorees
    if (nbIgnorees > 0) {
        printf("%d victimes ignorees (annee de naissance absente ou incoherente).\n", nbIgnorees);
    }
 // Verification si la liste est vide
    if (tete == NULL) {
        printf("Aucun age valide dans le fichier.\n");
        return;
    }

    menuAge(tete);
    libererListeAge(tete);
}

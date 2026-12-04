#include <stdio.h>
#include <stdlib.h>
#include "age_data.h"

#define AGE_MAX 120
#define LARGEUR_BARRE 30

char *nomsTypes[NB_TYPES] = {"non renseigne", "conducteurs", "passagers", "pietons"};
char *nomsGenres[NB_GENRES] = {"non releve", "hommes", "femmes"};

/* cherche le maillon d'un age, et le cree s'il n'existe pas encore
   la liste est triee de l'age le plus grand au plus petit :
   comme ca on affiche la pyramide dans le bon sens (les jeunes en bas) */
MaillonAge *trouverOuAjouterAge(MaillonAge **tete, uint8_t age) {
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

    /* calloc met tous les compteurs a 0 */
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

/* lit tout le fichier et construit la liste des ages
   nbIgnorees recupere le nombre de victimes dont on ne peut pas calculer l'age */
MaillonAge *lireFichierAge(char *nomFichier, uint32_t *nbIgnorees) {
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

    /* la premiere ligne contient le nom des colonnes, on la saute */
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

        /* annee de naissance absente (0000 dans le fichier) ou impossible :
           on ne peut pas placer la victime dans la pyramide */
        if (age < 0 || age > AGE_MAX) {
            (*nbIgnorees)++;
        }
        else {
            /* les valeurs qui ne sont pas dans l'enonce vont dans la case 0 */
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

/* nombre de victimes d'un maillon qui correspondent au type et au genre demandes
   (TOUS pour ne pas filtrer) */
uint32_t compterVictimes(MaillonAge *maillon, int type, int genre) {
    uint32_t total = 0;
    int t, g;

    for (t = 0; t < NB_TYPES; t++) {
        for (g = 0; g < NB_GENRES; g++) {
            if ((type == TOUS || type == t) && (genre == TOUS || genre == g)) {
                total = total + maillon->nb_victimes[t][g];
            }
        }
    }

    return total;
}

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

/* pour chaque age : pourcentage de conducteurs, passagers et pietons
   les pourcentages sont calcules sur toutes les victimes du filtre */
void afficherParType(MaillonAge *tete, int filtreGenre) {
    MaillonAge *courant;
    uint32_t total = 0;
    uint32_t nbNonRenseigne = 0;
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

    /* on cherche le plus grand pourcentage pour que la plus grande barre fasse LARGEUR_BARRE */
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
        /* on n'affiche pas les ages ou il n'y a personne avec ce filtre */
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

    printf("\nTotal : %u victimes\n", total);
    if (nbNonRenseigne > 0) {
        printf("Type d'usager non renseigne : %u victimes (compte dans le total)\n", nbNonRenseigne);
    }
}

/* vraie pyramide : les hommes a gauche, les femmes a droite */
void afficherParGenre(MaillonAge *tete, int filtreType) {
    MaillonAge *courant;
    uint32_t total = 0;
    uint32_t nbNonReleve = 0;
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
        barreHommes = (int)(pourcentageHommes * LARGEUR_BARRE / pourcentageMax);
        barreFemmes = (int)(pourcentageFemmes * LARGEUR_BARRE / pourcentageMax);

        /* cote gauche : la barre est collee au milieu */
        printf("%6.2f %% ", pourcentageHommes);
        afficherEspaces(LARGEUR_BARRE - barreHommes);
        afficherBarre(barreHommes);

        printf(" | %3d | ", courant->age);

        afficherBarre(barreFemmes);
        afficherEspaces(LARGEUR_BARRE - barreFemmes);
        printf(" %6.2f %%\n", pourcentageFemmes);

        courant = courant->suivant;
    }

    printf("\nTotal : %u victimes\n", total);
    if (nbNonReleve > 0) {
        printf("Genre non releve : %u victimes (compte dans le total)\n", nbNonReleve);
    }
}

/* lit un nombre entre min et max, et redemande tant que la saisie n'est pas bonne */
int lireChoix(int min, int max) {
    int choix, lecture, c;

    lecture = scanf("%d", &choix);
    while (lecture != 1 || choix < min || choix > max) {
        if (lecture == EOF) {
            printf("\nErreur : fin de la saisie.\n");
            exit(1);
        }
        /* on vide ce qui reste dans la saisie (par exemple des lettres) */
        c = getchar();
        while (c != '\n' && c != EOF) {
            c = getchar();
        }
        printf("Choix invalide, recommencez (entre %d et %d) : ", min, max);
        lecture = scanf("%d", &choix);
    }

    return choix;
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

/* fonction appelee par le main pour le mode AGE_DATA */
void modeAgeData(char *nomFichier) {
    MaillonAge *tete;
    uint32_t nbIgnorees;

    printf("Lecture du fichier en cours...\n");
    tete = lireFichierAge(nomFichier, &nbIgnorees);

    if (nbIgnorees > 0) {
        printf("%u victimes ignorees (annee de naissance absente ou incoherente).\n", nbIgnorees);
    }

    menuAge(tete);
    libererListeAge(tete);
}

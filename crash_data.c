#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"

// Construit une cle unique a partir de l'annee et de l'identifiant
long long calculerCle(int annee, int identifiant) {

    long long cle;
 // Reserve 8 chiffres pour l'identifiant de l'accident
    cle = annee * 100000000LL + identifiant;

    return cle;
}
// Recherche un vehicule dans la liste ou le cree s'il n'existe pas
Vehicule *trouverOuAjouterVehicule(Vehicule **tete,
                                 int identifiant, int trajet) {
    Vehicule *courant = *tete;
      // Parcours de la liste pour eviter les doublons
    while (courant != NULL) {

        if (courant->identifiant == identifiant) {
            return courant;
        }

        courant = courant->suivant;
    }
// Allocation d'un nouveau vehicule
 Vehicule *nouveau = malloc(sizeof(Vehicule));

    if (nouveau == NULL) {
        printf("Erreur : allocation impossible.\n");
        exit(1);
    }

    nouveau->identifiant = identifiant;
    nouveau->trajet = trajet;
      // La liste des victimes est initialement vide
    nouveau->victimes = NULL;
  // Insertion du nouveau vehicule en tete de liste
    nouveau->suivant = *tete;
    *tete = nouveau;

    return nouveau;
}

// Ajoute une victime dans la liste chainee d'un vehicule
void ajouterVictime(Vehicule *vehicule, int age,
                    int genre, int severite, int typeUsager) {

    Victime *nouveau = malloc(sizeof(Victime));

    if (nouveau == NULL) {
        printf("Erreur : allocation impossible.\n");
        exit(1);
    }

    // Initialisation des informations de la victime
    nouveau->age = age;
    nouveau->genre = genre;
    nouveau->severite = severite;
    nouveau->typeUsager = typeUsager;

    nouveau->suivant = vehicule->victimes;
    vehicule->victimes = nouveau;
}

// Lit le fichier CSV et construit l'AVL des accidents
pArbre lireFichierCrash(char *nomFichier) {

    FILE *fichier;
    char entete[256];

    // Initialisation de l'AVL vide
    pArbre a = NULL;
    pArbre accident;
    Vehicule *vehicule;
    Element e;

    int annee, identifiant, idVehicule, place;
    int usager, severite, genre, naissance, trajet;
    int lecture, age, h;

     // Ouverture du fichier en mode lecture
    fichier = fopen(nomFichier, "r");

    if (fichier == NULL) {
        printf("Erreur : ouverture impossible.\n");
        exit(1);
    }

  // Lecture de la premiere ligne contenant les noms des colonnes
    if (fgets(entete, 256, fichier) == NULL) {
        printf("Erreur : fichier vide.\n");
        exit(1);
    }
 // Lecture des neuf colonnes pour chaque victime
    while ((lecture = fscanf(fichier,
            "%d;%d;%d;%d;%d;%d;%d;%d;%d",
            &annee, &identifiant, &idVehicule,
            &place, &usager, &severite,
            &genre, &naissance, &trajet)) != EOF) {
 // Verification de la validite des donnees
        if (lecture != 9 || annee < 2005 ||
            annee > 2024 || identifiant < 0 ||
            identifiant > 99999999) {

            printf("Erreur : donnees invalides.\n");
            exit(1);
        }
  // Calcul de l'age au moment de l'accident
        age = annee - naissance;

        if (age < 0 || age > 120) {
            age = -1;
        }

         // Preparation d'un nouvel element de l'AVL
        e.cle = calculerCle(annee, identifiant);
        e.vehicules = NULL;

         // Recherche de l'accident pour eviter les doublons
        accident = rechercherAccident(a, e.cle);
       // Insertion dans l'AVL si l'accident n'existe pas
        if (accident == NULL) {
            h = 0;

            a = insertionAVL(a, e, &h);

            accident = rechercherAccident(a, e.cle);
        }

        vehicule = trouverOuAjouterVehicule(
            &accident->elmt.vehicules,
            idVehicule, trajet
        );

        ajouterVictime(vehicule, age, genre,
                       severite, usager);
    }

    fclose(fichier);
 // Retourne la racine de l'AVL
    return a;
}
void afficherAccident(pArbre accident) {

    Vehicule *vehicule;
    Victime *victime;
    int numero;

    if (accident == NULL) {
        printf("Accident introuvable.\n");
        return;
    }
 printf("\n===== ACCIDENT %lld =====\n", accident->elmt.cle);

    vehicule = accident->elmt.vehicules;

    while (vehicule != NULL) {

        printf("\nVehicule : %d\n", vehicule->identifiant);

        // Affichage du type de trajet
        if (vehicule->trajet == 1) {
            printf("Trajet : Domicile - travail\n");
   }
        else if (vehicule->trajet == 2) {
            printf("Trajet : Domicile - ecole\n");
        }
        else if (vehicule->trajet == 3) {
            printf("Trajet : Courses\n");
        }
        else if (vehicule->trajet == 4) {
            printf("Trajet : Deplacement professionnel\n");
        }
        else if (vehicule->trajet == 5) {
            printf("Trajet : Loisirs\n");
        }
        else if (vehicule->trajet >= 6) {
            printf("Trajet : Autres\n");
        }
        else {
            printf("Trajet : Non renseigne\n");
        }

        victime = vehicule->victimes;
        numero = 1;

        while (victime != NULL) {

            printf("\nVictime %d :\n", numero);

            // Affichage de l'age
            if (victime->age == -1) {
                printf("Age : Non renseigne\n");
            }
            else {
                printf("Age : %d ans\n", victime->age);
            }

            // Affichage du genre
            if (victime->genre == 1) {
                printf("Genre : Homme\n");
            }
            else if (victime->genre == 2) {
                printf("Genre : Femme\n");
            }
            else {
                printf("Genre : Non renseigne\n");
            }

            // Affichage du type d'usager
            if (victime->typeUsager == 1) {
                printf("Type : Conducteur\n");
            }
            else if (victime->typeUsager == 2) {
                printf("Type : Passager\n");
            }
            else if (victime->typeUsager == 3) {
                printf("Type : Pieton\n");
            }
            else {
                printf("Type : Non renseigne\n");
            }

            // Affichage de la severite
            if (victime->severite == 1) {
                printf("Severite : Indemne\n");
            }
            else if (victime->severite == 2) {
                printf("Severite : Tue\n");
            }
            else if (victime->severite == 3) {
                printf("Severite : Blesse grave\n");
            }
            else if (victime->severite == 4) {
                printf("Severite : Blesse leger\n");
            }
            else {
                printf("Severite : Non renseignee\n");
            }

            numero++;
            victime = victime->suivant;
        }

        vehicule = vehicule->suivant;
    }
}
void menuCrash(pArbre a) {

    int choix = 1;
    int annee;
    int identifiant;
    long long cle;
    pArbre accident;

    while (choix != 0) {

        printf("\n===== MENU CRASH_DATA =====\n");
        printf("1. Rechercher un accident\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");
if (scanf("%d", &choix) != 1) {
            printf("Erreur de saisie.\n");
            return;
        }

        if (choix == 1) {

            printf("Annee de l'accident : ");

            if (scanf("%d", &annee) != 1) {
                printf("Erreur de saisie.\n");
                return;
            }

            printf("Identifiant de l'accident : ");

            if (scanf("%d", &identifiant) != 1) {
                printf("Erreur de saisie.\n");
                return;
            }
 if (annee < 2005 || annee > 2024) {
                printf("Annee invalide.\n");
            }
            else if (identifiant < 0 || identifiant > 99999999) {
                printf("Identifiant invalide.\n");
            }
            else {

                cle = calculerCle(annee, identifiant);

                accident = rechercherAccident(a, cle);

                afficherAccident(accident);
            }
        }
        else if (choix == 0) {
            printf("Fin du programme.\n");
        }
        else {
            printf("Choix invalide.\n");
        }
    }
}

void libererVictimes(Victime *tete) {

    Victime *temp;

    while (tete != NULL) {

        temp = tete;

        tete = tete->suivant;

        free(temp);
    }
}

void libererVehicules(Vehicule *tete) {

    Vehicule *temp;

    while (tete != NULL) {

        temp = tete;

        tete = tete->suivant;

        libererVictimes(temp->victimes);

        free(temp);
    }
}

void libererAVL(pArbre a) {

    if (a != NULL) {

        libererAVL(a->fg);

        libererAVL(a->fd);

        libererVehicules(a->elmt.vehicules);

        free(a);
    }
}
void modeCrashData(char *nomFichier) {

    pArbre a;

    a = lireFichierCrash(nomFichier);

    if (a == NULL) {
        printf("Aucun accident dans le fichier.\n");
        return;
    }

    menuCrash(a);

    libererAVL(a);
}

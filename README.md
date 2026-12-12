# Crash Tech

Projet réalisé en langage C, ce programme permet d'analyser les données des accidents de la route entre 2005 et 2024 à partir d'un fichier CSV.

## Fonctionnement

Le programme prend deux arguments : le mode de traitement choisi et le nom du fichier CSV.

- **YEAR_DATA** : utilise un tableau statique de 20 cases, une par année. Ce mode affiche le nombre total d'accidents et les différentes sévérités (indemnes, morts, blessés graves et blessés légers). L'utilisateur saisit une année entre 2005 et 2024 ou 0 pour quitter.

- **AGE_DATA** : utilise une liste chaînée dans laquelle chaque maillon représente un âge. Ce mode affiche des pyramides des âges en pourcentage, avec la possibilité de filtrer par genre, par type d'usager ou par les deux simultanément. L'utilisateur choisit une option parmi les trois proposées dans le menu ou saisit 0 pour quitter.

- **CRASH_DATA** : utilise un arbre AVL pour stocker les accidents et des listes chaînées pour stocker les véhicules et les victimes. L'utilisateur saisit 1 pour rechercher un accident à partir de son année et de son identifiant. Le programme affiche les véhicules, leurs types de trajets et les informations sur les victimes. L'utilisateur saisit 0 pour quitter.

## Compilation et lancement

GCC et Make doivent être installés sous Linux. Placer le fichier `data.csv` dans le dossier du projet et ouvrir un terminal dans ce dossier.

    make
    ./crashTech YEAR_DATA data.csv
    ./crashTech AGE_DATA data.csv
    ./crashTech CRASH_DATA data.csv

Pour supprimer les fichiers générés lors de la compilation :

    make clean

## Organisation des fichiers

- `main.c` : vérification des arguments et lancement du mode choisi.
- `year_data.c` / `year_data.h` : lecture du CSV, statistiques par année et menu YEAR_DATA.
- `age_data.c` / `age_data.h` : gestion de la liste chaînée, affichage des pyramides des âges et menu AGE_DATA.
- `crash_data.c` / `crash_data.h` : lecture du CSV, gestion des accidents, des véhicules, des victimes et menu CRASH_DATA.
- `avl.c` / `avl.h` : création, insertion, recherche, rotations et équilibrage de l'arbre AVL.
- `Makefile` : compilation automatique et nettoyage du programme.

## Auteurs

- MASMOUDI Ayman
- MECHERFI Nueman
- OUFFA Isaac


- NOM Prénom

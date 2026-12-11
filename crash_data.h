#ifndef CRASH_DATA_H
#define CRASH_DATA_H

// 1 ère structure : Liste chainee des victimes
typedef struct Victime {
    int age;
    int genre;
    int severite;
    int typeUsager;
    struct Victime *suivant;
} Victime;

// 2ème structure: Liste chainee des vehicules
typedef struct Vehicule {
    int identifiant;
    int trajet;

    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

typedef struct Element {
    long long cle;
    Vehicule *vehicules;
} Element;
// Structure de l'AVL
typedef struct Arbre {
    Element elmt;
    struct Arbre *fg;
    struct Arbre *fd;
    int equilibre;
} Arbre;
typedef Arbre *pArbre;

#endif

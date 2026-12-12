#ifndef AVL_H
#define AVL_H

typedef struct Victime {
    int age;
    int genre;
    int severite;
    int typeUsager;
    struct Victime *suivant;
} Victime;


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


typedef struct Arbre {
    Element elmt;
    struct Arbre *fg;
    struct Arbre *fd;
    int equilibre;
} Arbre;

typedef Arbre *pArbre;


// Prototypes
pArbre creerArbre(Element e);

pArbre rotationGauche(pArbre a);
pArbre rotationDroite(pArbre a);

pArbre doubleRotationGauche(pArbre a);
pArbre doubleRotationDroite(pArbre a);

pArbre equilibrerAVL(pArbre a);

pArbre insertionAVL(pArbre a, Element e, int *h);

pArbre rechercherAccident(pArbre a, long long cle);
#endif

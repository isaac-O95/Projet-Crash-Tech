#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"

pArbrecreerArbre(Element e) {

    pArbre noeud;

    noeud = malloc(sizeof(Arbre));

    if (noeud == NULL) {
        printf("Erreur : allocation impossible.\n");
        exit(1);
    }

    noeud->elmt = e;
    noeud->fg = NULL;
    noeud->fd = NULL;
    noeud->equilibre = 0;

    return noeud;
}

int minimum(int a, int b) {
    if (a < b) {
        return a;
    }
    else {
        return b;
    }
}

int maximum(int a, int b) {
    if (a > b) {
        return a;
    }
    else {
        return b;
    }
}

pArbre rotationDroite(pArbre a) {

    if (a == NULL || a->fg == NULL) {
        return a;
    }

    pArbre pivot = a->fg;

    a->fg = pivot->fd;
    pivot->fd = a;

    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->equilibre = eq_a - minimum(eq_p, 0) + 1;

    pivot->equilibre = eq_p + maximum(a->equilibre, 0) + 1;

    return pivot;
}

pArbre rotationGauche(pArbre a) {

    if (a == NULL || a->fd == NULL) {
        return a;
    }

    pArbre pivot = a->fd;

    a->fd = pivot->fg;
    pivot->fg = a;

    int eq_a = a->equilibre;
    int eq_p = pivot->equilibre;

    a->equilibre = eq_a - maximum(eq_p, 0) - 1;

    pivot->equilibre = eq_p + minimum(a->equilibre, 0) - 1;

    return pivot;
}

pArbre doubleRotationGauche(pArbre a) {

    if (a == NULL || a->fd == NULL) {
        return a;
    }

    a->fd = rotationDroite(a->fd);

    return rotationGauche(a);
}

pArbre doubleRotationDroite(pArbre a) {

    if (a == NULL || a->fg == NULL) {
        return a;
    }

    a->fg = rotationGauche(a->fg);

    return rotationDroite(a);
}

pArbre equilibrerAVL(pArbre a );
    if (a==NULL){
   return a;
    }
if (a->equilibre >= 2){
   if ( a->fd-> equilibre >= 0){

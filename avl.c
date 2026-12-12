#include <stdio.h>
#include <stdlib.h>
#include "avl.h"

pArbre creerArbre(Element e) {

    pArbre noeud = malloc(sizeof(Arbre));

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

pArbre equilibrerAVL(pArbre a) {

    if (a == NULL) {
        return a;
    }

    if (a->equilibre >= 2) {

        if (a->fd->equilibre >= 0) {
            return rotationGauche(a);
        }
        else {
            return doubleRotationGauche(a);
        }
    }

    else if (a->equilibre <= -2) {

        if (a->fg->equilibre <= 0) {
            return rotationDroite(a);
        }
        else {
            return doubleRotationDroite(a);
        }
    }

    return a;
}
pArbre insertionAVL(pArbre a, Element e, int *h) {

    if (a == NULL) {
        *h = 1;
        return creerArbre(e);
    }

    else if (e.cle < a->elmt.cle) {
        a->fg = insertionAVL(a->fg, e, h);
        *h = -*h;
    }

    else if (e.cle > a->elmt.cle) {
        a->fd = insertionAVL(a->fd, e, h);
    }

    else {
        *h = 0;
        return a;
    }

    if (*h != 0) {

        a->equilibre = a->equilibre + *h;

        a = equilibrerAVL(a);

        if (a->equilibre == 0) {
            *h = 0;
        }
        else {
            *h = 1;
        }
    }

    return a;
}

pArbre rechercherAccident(pArbre a, long long cle) {

    if (a == NULL) {
        return NULL;
    }

    if (cle == a->elmt.cle) {
        return a;
    }

    else if (cle < a->elmt.cle) {
        return rechercherAccident(a->fg, cle);
    }

    else {
        return rechercherAccident(a->fd, cle);
    }
}

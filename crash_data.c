#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"

#include <stdio.h>
#include <stdlib.h>
#include "crash_data.h"

Arbre *creerArbre(Element e) {

    Arbre *noeud;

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

# Projet-Crash-Tech
Projet Crash Tech

## Compilation

```
make
```

Pour supprimer les fichiers generes par la compilation :

```
make clean
```

## Execution

```
./crashTech <TRAITEMENT> <fichier.csv>
```

### AGE_DATA

```
./crashTech AGE_DATA data.csv
```

Affiche la pyramide des ages des victimes (en pourcentage). Dans le menu on choisit :
- la pyramide par type d'usager (conducteurs, passagers, pietons), avec un filtre possible sur le genre
- la pyramide par genre (hommes a gauche, femmes a droite), avec un filtre possible sur le type d'usager

0 pour quitter.

Les victimes dont l'annee de naissance est absente (0000) ou incoherente ne sont pas comptees, leur nombre est affiche au chargement.

#ifndef CATEGORIE_H
#define CATEGORIE_H

#include "lib.h"

typedef struct {
    int identifiant;
    char nom[50];
    double prix_inscription;
    int duree_reservation; /* duree maximale en minutes */
    int temps_tour;        /* duree d'un tour en minutes */
    Niveau niveau;
} Categorie;

/* Fonctions sur un element (CDC 3.1.2) */
int creerCategorie(int id, Categorie *out);
void afficherCategorie(const Categorie *c);
int modifierUneCategorie(Categorie *c);

/* Fonctions sur le tableau statique (CDC 3.1.3) */
void afficherCategories(const Categorie tab[], int nb);
int chercherIndexCategorieParId(const Categorie tab[], int nb, int id);
int nomCategorieExiste(const Categorie tab[], int nb, const char *nom, int exclureId);
void ajouterCategorie(Categorie tab[], int *nb);
void afficherUneCategorie(const Categorie tab[], int nb);
void modifierCategorie(Categorie tab[], int nb);

#endif

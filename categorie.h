#ifndef CATEGORIE_H
#define CATEGORIE_H

#include "lib.h"

typedef struct Categorie {
    int identifiant;
    char nom[50];
    float prix_inscription;
    int duree_reservation; // en minutes
    char niveau[30];       // Debutant, Intermediaire, Expert
    struct Categorie *suivant;
} Categorie;

// Fonctions unitaires sur un element
Categorie saisirCategorie(int id);
void afficherCategorie(Categorie c);
void modifierUneCategorie(Categorie *c);

// Fonctions sur la liste chainee
void ajouterCategorie(Categorie **tete);
void afficherCategories(Categorie *tete);
void afficherUneCategorie(Categorie *tete);
void modifierCategorie(Categorie *tete);
Categorie* chercherCategorieParId(Categorie *tete, int id);
void sauvegarderCategories(Categorie *tete);
void chargerCategories(Categorie **tete);
void libererCategories(Categorie **tete);

#endif

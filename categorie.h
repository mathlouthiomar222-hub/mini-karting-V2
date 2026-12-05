#ifndef CATEGORIE_H
#define CATEGORIE_H

#include "lib.h"

typedef struct Categorie {
    int identifiant;
    char nom[50];
    float prix_inscription;
    int duree_reservation; // duree maximale d'une course, en minutes
    int temps_tour;        // temps unitaire d'un tour, en minutes (CDC 4.3.1)
    Niveau niveau;         // DEBUTANT, INTERMEDIAIRE, EXPERT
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

#ifndef CATEGORIE_H
#define CATEGORIE_H

#include "lib.h"

typedef struct Categorie {
    int identifiant;
    char libelle[50];
    int puissance;
    float tarif;
    struct Categorie *suivant; // Pointeur vers le maillon suivant
} Categorie;

// Opérations CRUD dynamiques
void ajouterCategorie(Categorie **tete);
void afficherCategories(Categorie *tete);
Categorie* chercherCategorieParId(Categorie *tete, int id);
void supprimerCategorie(Categorie **tete, int id);

// Gestion mémoire et persistance (Fichiers)
void sauvegarderCategories(Categorie *tete);
void chargerCategories(Categorie **tete);
void libererCategories(Categorie **tete);

#endif

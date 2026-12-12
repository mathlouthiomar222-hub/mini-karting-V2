#ifndef CATEGORIE_H
#define CATEGORIE_H

#include "lib.h"

typedef struct Categorie {
    int identifiant;
    char nom[50];
    double prix_inscription;
    int duree_reservation; /* duree maximale d'une course en minutes */
    int temps_tour;        /* temps unitaire d'un tour en minutes */
    Niveau niveau;
    struct Categorie *suivant;
} Categorie;

/* Fonctions unitaires sur un element */
int saisirCategorie(int id, Categorie *out);
void afficherCategorie(const Categorie *c);
int modifierUneCategorie(Categorie *c);

/* Fonctions sur la liste chainee */
void ajouterCategorie(Categorie **tete);
void afficherCategories(const Categorie *tete);
void afficherUneCategorie(const Categorie *tete);
void modifierCategorie(Categorie *tete, int (*peutModifierDuree)(void *ctx, int idCat), void *ctx);
Categorie* chercherCategorieParId(Categorie *tete, int id);
int nomCategorieExiste(const Categorie *tete, const char *nom, int exclureId);
int sauvegarderCategories(const Categorie *tete);
int chargerCategories(Categorie **tete);
void libererCategories(Categorie **tete);

#endif

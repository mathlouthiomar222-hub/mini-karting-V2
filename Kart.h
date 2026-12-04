#ifndef KART_H
#define KART_H

#include "lib.h"
#include "categorie.h"

typedef struct Kart {
    int numero;
    char modele[50];
    int id_categorie;
    char etat[20]; // "disponible", "en_course", "en_revision"
    struct Kart *suivant;
} Kart;

void ajouterKart(Kart **tete, Categorie *listeCategories);
void afficherKarts(Kart *tete);
Kart* chercherKartParNumero(Kart *tete, int num);
void supprimerKart(Kart **tete, int num);

void sauvegarderKarts(Kart *tete);
void chargerKarts(Kart **tete);
void libererKarts(Kart **tete);

#endif

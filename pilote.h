#ifndef PILOTE_H
#define PILOTE_H

#include "lib.h"

typedef struct Pilote {
    int matricule;
    char nom[50];
    char prenom[50];
    int age;
    struct Pilote *suivant;
} Pilote;

void ajouterPilote(Pilote **tete);
void afficherPilotes(Pilote *tete);
Pilote* chercherPiloteParMatricule(Pilote *tete, int mat);
void supprimerPilote(Pilote **tete, int mat);

void sauvegarderPilotes(Pilote *tete);
void chargerPilotes(Pilote **tete);
void libererPilotes(Pilote **tete);

#endif

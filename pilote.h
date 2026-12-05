#ifndef PILOTE_H
#define PILOTE_H

#include "lib.h"

typedef struct Pilote {
    int matricule;
    char nom[60];
    char niveau[30]; // Debutant, Intermediaire, Expert
    int nb_courses;  // Pour statistique / bonus classement
    struct Pilote *suivant;
} Pilote;

void ajouterPilote(Pilote **tete);
void afficherPilotes(Pilote *tete);
void afficherUnPilote(Pilote *tete);
void modifierPilote(Pilote *tete);
void supprimerPilote(Pilote **tete);
Pilote* chercherPiloteParMatricule(Pilote *tete, int mat);
void sauvegarderPilotes(Pilote *tete);
void chargerPilotes(Pilote **tete);
void libererPilotes(Pilote **tete);

#endif

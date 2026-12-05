#ifndef PILOTE_H
#define PILOTE_H

#include "lib.h"

typedef struct Pilote {
    int matricule;
    char nom[60];
    char niveau[30]; // Debutant, Intermediaire, Expert
    int nb_courses;
    struct Pilote *suivant;
} Pilote;

// Fonctions unitaires sur un element
Pilote saisirPilote(int matricule);
void afficherPilote(Pilote p);
void modifierUnPilote(Pilote *p);

// Fonctions sur la liste chainee
void ajouterPilote(Pilote **tete);
void afficherPilotes(Pilote *tete);
void afficherUnPilote(Pilote *tete);
void modifierPilote(Pilote *tete);
Pilote* chercherPiloteParMatricule(Pilote *tete, int matricule);
void sauvegarderPilotes(Pilote *tete);
void chargerPilotes(Pilote **tete);
void libererPilotes(Pilote **tete);

#endif

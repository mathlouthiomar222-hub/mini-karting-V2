#ifndef PILOTE_H
#define PILOTE_H

#include "lib.h"

typedef struct Pilote {
    int matricule;
    char nom[60];
    Niveau niveau;
    int nb_courses;
    struct Pilote *suivant;
} Pilote;

/* Fonctions unitaires sur un element */
int saisirPilote(int matricule, Pilote *out);
void afficherPilote(const Pilote *p);
int modifierUnPilote(Pilote *p);

/* Fonctions sur la liste chainee */
void ajouterPilote(Pilote **tete);
void afficherPilotes(const Pilote *tete);
void afficherUnPilote(const Pilote *tete);
void modifierPilote(Pilote *tete, int (*peutModifierNiveau)(void *ctx, int matPilote), void *ctx);
Pilote* chercherPiloteParMatricule(Pilote *tete, int matricule);
int nomPiloteExiste(const Pilote *tete, const char *nom, int exclureMatricule);
int sauvegarderPilotes(const Pilote *tete);
int chargerPilotes(Pilote **tete);
void libererPilotes(Pilote **tete);

#endif

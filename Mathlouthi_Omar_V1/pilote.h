#ifndef PILOTE_H
#define PILOTE_H

#include "lib.h"

typedef struct {
    int matricule;
    char nom[60];
    Niveau niveau;
    int nb_courses;
} Pilote;

/* Fonctions sur un element (CDC 3.1.2) */
int creerPilote(int matricule, Pilote *out);
void afficherPilote(const Pilote *p);
int modifierUnPilote(Pilote *p);

/* Fonctions sur le tableau statique (CDC 3.1.3) */
void afficherPilotes(const Pilote tab[], int nb);
int chercherIndexPiloteParMatricule(const Pilote tab[], int nb, int matricule);
int nomPiloteExiste(const Pilote tab[], int nb, const char *nom, int exclureMatricule);
void ajouterPilote(Pilote tab[], int *nb);
void afficherUnPilote(const Pilote tab[], int nb);
void modifierPilote(Pilote tab[], int nb);

#endif

#ifndef ECURIE_H
#define ECURIE_H

#include "lib.h"
#include "categorie.h"
#include "pilote.h"
#include "Kart.h"
#include "Course.h"

typedef struct {
    Categorie categories[MAX_CATEGORIES];
    int nbCategories;
    Kart karts[MAX_KARTS];
    int nbKarts;
    Pilote pilotes[MAX_PILOTES];
    int nbPilotes;
    Course courses[MAX_COURSES];
    int nbCourses;
    double caisse;
} Ecurie;

void initialiserEcurie(Ecurie *e);
void supprimerCategorieSecurisee(Ecurie *e);
void supprimerPiloteSecurise(Ecurie *e);
void supprimerKartSecurise(Ecurie *e);
void consulterEtatEcurie(const Ecurie *e);
void menuPrincipal(Ecurie *e);

#endif

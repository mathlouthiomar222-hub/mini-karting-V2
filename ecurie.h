#ifndef ECURIE_H
#define ECURIE_H

#include "lib.h"
#include "categorie.h"
#include "pilote.h"
#include "Kart.h"
#include "Course.h"

void nettoyerEcran();
void sauvegarderCaisse(float caisse);
void chargerCaisse(float *caisse);

void validerInscription(Course **courses, Pilote *pilotes, Categorie *categories, Kart *karts, float *caisse);
void lancerCoursesEnAttente(Course *courses, Pilote *pilotes, Categorie *categories, Kart *karts, float *caisse);
void reviserKart(Kart *karts, float *caisse);
void consulterEtatEcurie(Categorie *categories, Pilote *pilotes, Kart *karts, Course *courses, float caisse);
void afficherStatistiquesEcurie(Pilote *pilotes, Kart *karts, Course *courses, float caisse);

void menuPrincipal(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, float *caisse);

#endif

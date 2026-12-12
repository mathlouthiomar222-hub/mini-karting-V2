#ifndef ECURIE_H
#define ECURIE_H

#include "lib.h"
#include "categorie.h"
#include "pilote.h"
#include "Kart.h"
#include "Course.h"

/* Persistance financiere (caisse.txt) */
int sauvegarderCaisse(const StatsFinancieres *fin);
void chargerCaisse(StatsFinancieres *fin);
void reconcilierDonneesApresChargement(Categorie *categories, Pilote *pilotes, Kart *karts, Course *courses);

/* Suppressions avec controle d'integrite referentielle */
void supprimerCategorieSecurisee(Categorie **categories, Kart *karts, Course *courses);
void supprimerPiloteSecurise(Pilote **pilotes, Course *courses);
void supprimerKartSecurise(Kart **karts, Course *courses);

/* Logique metier & temps reel (CDC 4.3) */
int actualiserSysteme(Categorie *categories, Pilote *pilotes, Kart *karts, Course *courses, StatsFinancieres *fin);
void validerInscription(Course **courses, Pilote *pilotes, Categorie *categories, Kart *karts, StatsFinancieres *fin);
void lancerCoursesEnAttente(Course *courses, Pilote *pilotes, Categorie *categories, Kart *karts, StatsFinancieres *fin);
void reviserKart(Kart *karts, StatsFinancieres *fin);
void simulerAvancementTemps(Kart *karts);

/* Consultation & Bonus (CDC 4.4) */
void consulterEtatEcurie(const Categorie *categories, const Pilote *pilotes, const Kart *karts, const Course *courses, const StatsFinancieres *fin);
void afficherClassementPilotes(const Pilote *pilotes);
void afficherStatistiquesEcurie(const Categorie *categories, const Pilote *pilotes, const Kart *karts, const Course *courses, const StatsFinancieres *fin);

void menuPrincipal(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, StatsFinancieres *fin);

#endif

#ifndef ECURIE_H
#define ECURIE_H

#include "lib.h"
#include "categorie.h"
#include "kart.h"
#include "pilote.h"
#include "course.h"

void menuPrincipal(Categorie **categories, Kart **karts, Pilote **pilotes, Course **courses, float *caisse);
void menuCategories(Categorie **categories);
void menuPilotes(Pilote **pilotes);
void menuKarts(Kart **karts, Categorie *categories, float *caisse);
void menuCourses(Course **courses, Pilote *pilotes, Kart *karts, Categorie *categories, float *caisse);

void terminerCourse(Course *courses, Kart *karts, Categorie *categories, float *caisse);
void reviserKart(Kart *karts, float *caisse);

#endif

#ifndef COURSE_H
#define COURSE_H

#include "lib.h"
#include "pilote.h"
#include "kart.h"
#include "categorie.h"

typedef struct Course {
    int identifiant;
    int matricule_pilote;
    int numero_kart;
    int id_categorie;
    char date[20];   // Format "JJ/MM/AAAA HH:MM" via <time.h>
    char statut[20]; // "en_attente", "en_cours", "terminee"
    struct Course *suivant;
} Course;

void ajouterCourse(Course **tete, Pilote *pilotes, Kart *karts, Categorie *categories);
void afficherCourses(Course *tete);
Course* chercherCourseParId(Course *tete, int id);
void supprimerCourse(Course **tete, int id);

void sauvegarderCourses(Course *tete);
void chargerCourses(Course **tete);
void libererCourses(Course **tete);

#endif

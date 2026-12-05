#ifndef COURSE_H
#define COURSE_H

#include "lib.h"
#include "pilote.h"
#include "categorie.h"

typedef struct Course {
    int identifiant;
    int matricule_pilote;
    int id_categorie;
    char etat[20]; // "en_attente", "en_cours", "realisee"
    char date_creation[30];
    struct Course *suivant;
} Course;

Course* creerCourse(Course **tete, int matPilote, int idCat, const char *etatInitial);
void afficherCourses(Course *tete);
void afficherUneCourse(Course *tete);
void modifierCourse(Course *tete, Pilote *pilotes, Categorie *categories);
void supprimerCourse(Course **tete);
Course* chercherCourseParId(Course *tete, int id);
void sauvegarderCourses(Course *tete);
void chargerCourses(Course **tete);
void libererCourses(Course **tete);

#endif

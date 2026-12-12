#ifndef COURSE_H
#define COURSE_H

#include "lib.h"
#include "pilote.h"
#include "categorie.h"
#include "Kart.h"

typedef struct Course {
    int identifiant;
    int matricule_pilote;
    int id_categorie;
    int nb_tours;
    EtatCourse etat;
    char date_creation[30];
    struct Course *suivant;
} Course;

/* Fonctions unitaires sur un element */
Course saisirCourse(int id, int matPilote, int idCat, int nbTours, EtatCourse etatInitial);
void afficherCourse(const Course *c);
int modifierUneCourse(Course *c, Categorie *categories, Pilote *pilotes, Kart *karts);

/* Fonctions sur la liste chainee */
Course* creerCourse(Course **tete, int matPilote, int idCat, int nbTours, EtatCourse etatInitial);
void afficherCourses(const Course *tete);
void afficherUneCourse(const Course *tete);
void modifierCourse(Course *tete, Categorie *categories, Pilote *pilotes, Kart *karts);
void supprimerCourse(Course **tete);
Course* chercherCourseParId(Course *tete, int id);
int sauvegarderCourses(const Course *tete);
int chargerCourses(Course **tete);
void libererCourses(Course **tete);

#endif

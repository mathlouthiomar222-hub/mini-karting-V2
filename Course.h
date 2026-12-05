#ifndef COURSE_H
#define COURSE_H

#include "lib.h"
#include "pilote.h"
#include "categorie.h"

typedef struct Course {
    int identifiant;
    int matricule_pilote;
    int id_categorie;
    int nb_tours;          // duree de la course = nb_tours x temps_tour de la categorie
    EtatCourse etat;       // EN_ATTENTE, EN_COURS, REALISEE
    char date_creation[30];
    struct Course *suivant;
} Course;

// Fonctions unitaires sur un element
Course saisirCourse(int id, int matPilote, int idCat, int nbTours, EtatCourse etatInitial);
void afficherCourse(Course c);
void modifierUneCourse(Course *c, Pilote *pilotes);

// Fonctions sur la liste chainee
Course* creerCourse(Course **tete, int matPilote, int idCat, int nbTours, EtatCourse etatInitial);
void afficherCourses(Course *tete);
void afficherUneCourse(Course *tete);
void modifierCourse(Course *tete, Pilote *pilotes);
void supprimerCourse(Course **tete);
Course* chercherCourseParId(Course *tete, int id);
void sauvegarderCourses(Course *tete);
void chargerCourses(Course **tete);
void libererCourses(Course **tete);

#endif

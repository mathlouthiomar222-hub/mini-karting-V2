#ifndef COURSE_H
#define COURSE_H

#include "lib.h"
#include "pilote.h"
#include "categorie.h"
#include "Kart.h"

typedef struct {
    int identifiant;
    int matricule_pilote;
    int id_categorie;
    int nb_tours;
    EtatCourse etat;
    char date_creation[30];
} Course;

/* Fonctions sur un element (CDC 3.1.2) */
Course creerCourseElement(int id, int matPilote, int idCat, int nbTours, EtatCourse etatInitial);
void afficherCourse(const Course *c);
int modifierUneCourse(Course *c, const Categorie categories[], int nbCategories, const Pilote pilotes[], int nbPilotes);

/* Fonctions sur le tableau statique (CDC 3.1.3) */
void afficherCourses(const Course tab[], int nb);
int chercherIndexCourseParId(const Course tab[], int nb, int id);
void ajouterCourse(Course tab[], int *nb,
                   const Pilote pilotes[], int nbPilotes,
                   const Categorie categories[], int nbCategories,
                   const Kart karts[], int nbKarts);
void afficherUneCourse(const Course tab[], int nb);
void modifierCourse(Course tab[], int nb,
                    const Categorie categories[], int nbCategories,
                    const Pilote pilotes[], int nbPilotes);
void supprimerCourse(Course tab[], int *nb);

#endif

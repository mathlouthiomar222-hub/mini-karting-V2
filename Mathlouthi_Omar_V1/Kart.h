#ifndef KART_H
#define KART_H

#include "lib.h"
#include "categorie.h"

typedef struct {
    int identifiant;
    int id_categorie;
    int max_courses;
    int compteur_courses;
    double prix;
    double cout_revision;
    EtatKart etat;
    int course_en_cours; /* -1 si aucune */
    time_t date_disponibilite;
} Kart;

/* Fonctions sur un element (CDC 3.1.2) */
int creerKart(int id, int idCat, double prixAchat, Kart *out);
void afficherKart(const Kart *k);
int modifierUnKart(Kart *k);
int minutesRestantes(time_t fin);

/* Fonctions sur le tableau statique (CDC 3.1.3) */
void afficherKarts(const Kart tab[], int nb);
int chercherIndexKartParId(const Kart tab[], int nb, int id);
int chercherIndexKartParCategorie(const Kart tab[], int nb, int idCat);
void ajouterKart(Kart tab[], int *nb, const Categorie categories[], int nbCategories, double *caisse);
void afficherUnKart(const Kart tab[], int nb);
void modifierKart(Kart tab[], int nb);

#endif

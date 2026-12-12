#ifndef KART_H
#define KART_H

#include "lib.h"
#include "categorie.h"

typedef struct Kart {
    int identifiant;
    int id_categorie;
    int max_courses;
    int compteur_courses;
    double prix;
    double cout_revision;
    EtatKart etat;
    int course_en_cours; /* -1 si aucune */
    time_t date_disponibilite;
    time_t date_ajout;
    struct Kart *suivant;
} Kart;

/* Fonctions unitaires sur un element */
int saisirKart(int id, int idCat, double prixAchat, Kart *out);
void afficherKart(const Kart *k);
int modifierUnKart(Kart *k);
int minutesRestantes(time_t fin);

/* Fonctions sur la liste chainee */
void ajouterKart(Kart **tete, Categorie *categories, StatsFinancieres *fin);
void afficherKarts(const Kart *tete);
void afficherUnKart(const Kart *tete);
void modifierKart(Kart *tete);
Kart* chercherKartParId(Kart *tete, int id);
Kart* chercherKartParCategorie(Kart *tete, int idCat);
int sauvegarderKarts(const Kart *tete);
int chargerKarts(Kart **tete);
void libererKarts(Kart **tete);

#endif

#ifndef KART_H
#define KART_H

#include "lib.h"
#include "categorie.h"

typedef struct Kart {
    int identifiant;
    int id_categorie;
    int max_courses;
    int compteur_courses;
    float prix;
    float cout_revision;
    char etat[25];              // "libre", "en_course", "attente_revision", "revision"
    int course_en_cours;        // ID de la course en cours (-1 si aucune)
    time_t date_disponibilite;  // Heure a laquelle le kart sera libre
    struct Kart *suivant;
} Kart;

// Fonctions unitaires sur un element
Kart saisirKart(int id, int idCat, float prixAchat);
void afficherKart(Kart k);
void modifierUnKart(Kart *k);

// Fonctions sur la liste chainee
void ajouterKart(Kart **tete, Categorie *categories, float *caisse);
void afficherKarts(Kart *tete);
void afficherUnKart(Kart *tete);
void modifierKart(Kart *tete);
Kart* chercherKartParId(Kart *tete, int id);
Kart* chercherKartParCategorie(Kart *tete, int idCat);
void actualiserEtatsKarts(Kart *tete);
void sauvegarderKarts(Kart *tete);
void chargerKarts(Kart **tete);
void libererKarts(Kart **tete);

#endif

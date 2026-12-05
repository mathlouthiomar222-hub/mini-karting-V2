#include "categorie.h"

// Prochain identifiant : sauvegarde en tete de categories.txt, ne recule jamais
static int nextIdCategorie = 1;

#define MESSAGE_NIVEAU_CAT "Niveau (1. Debutant | 2. Intermediaire | 3. Expert) : "

// --- Fonctions unitaires sur un element ---
Categorie saisirCategorie(int id) {
    Categorie c;
    c.identifiant = id;
    lireChaine("Nom de la categorie : ", c.nom, sizeof(c.nom));
    c.prix_inscription = lireFlottant("Prix d'inscription (pieces > 0) : ", 0.01f, 100000.0f);
    c.duree_reservation = lireEntier("Duree maximale de reservation (minutes >= 1) : ", 1, 1440);
    c.temps_tour = lireEntier("Temps unitaire d'un tour (minutes, <= duree max) : ", 1, c.duree_reservation);
    c.niveau = saisirNiveau(MESSAGE_NIVEAU_CAT);
    c.suivant = NULL;
    return c;
}

void afficherCategorie(Categorie c) {
    printf("Categorie #%d | Nom: %s | Prix: %.2f pieces | Duree max: %d min | Tour: %d min | Niveau: %s\n",
           c.identifiant, c.nom, c.prix_inscription, c.duree_reservation, c.temps_tour,
           niveauVersTexte(c.niveau));
}

void modifierUneCategorie(Categorie *c) {
    if (c == NULL) return;
    lireChaine("Nouveau nom : ", c->nom, sizeof(c->nom));
    c->prix_inscription = lireFlottant("Nouveau prix d'inscription (> 0) : ", 0.01f, 100000.0f);
    c->duree_reservation = lireEntier("Nouvelle duree maximale de reservation (min >= 1) : ", 1, 1440);
    c->temps_tour = lireEntier("Nouveau temps unitaire d'un tour (min, <= duree max) : ", 1, c->duree_reservation);
    c->niveau = saisirNiveau(MESSAGE_NIVEAU_CAT);
}

// --- Fonctions sur la liste chainee ---
Categorie* chercherCategorieParId(Categorie *tete, int id) {
    Categorie *c = tete;
    while (c != NULL) {
        if (c->identifiant == id) return c;
        c = c->suivant;
    }
    return NULL;
}

void ajouterCategorie(Categorie **tete) {
    Categorie *nouveau = (Categorie*)malloc(sizeof(Categorie));
    if (nouveau == NULL) return;

    *nouveau = saisirCategorie(nextIdCategorie++);

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Categorie *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        c->suivant = nouveau;
    }
    printf("Categorie #%d (%s) ajoutee avec succes.\n", nouveau->identifiant, nouveau->nom);
}

void afficherCategories(Categorie *tete) {
    if (tete == NULL) {
        printf("Aucune categorie enregistree.\n");
        return;
    }
    printf("\n--- LISTE DES CATEGORIES ---\n");
    Categorie *c = tete;
    while (c != NULL) {
        afficherCategorie(*c);
        c = c->suivant;
    }
}

void afficherUneCategorie(Categorie *tete) {
    int id = lireEntier("ID de la categorie : ", 1, 1000000);
    Categorie *c = chercherCategorieParId(tete, id);
    if (c == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }
    afficherCategorie(*c);
}

void modifierCategorie(Categorie *tete) {
    if (tete == NULL) {
        printf("Aucune categorie a modifier.\n");
        return;
    }
    afficherCategories(tete);
    int id = lireEntier("ID de la categorie a modifier : ", 1, 1000000);
    Categorie *c = chercherCategorieParId(tete, id);
    if (c == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }
    modifierUneCategorie(c);
    printf("Categorie #%d modifiee avec succes.\n", c->identifiant);
}

// Format : #next=N puis une ligne par categorie
// id;nom;prix;duree_max;niveau;temps_tour
void sauvegarderCategories(Categorie *tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "w");
    if (f == NULL) return;
    ecrireLigneCompteur(f, nextIdCategorie);
    Categorie *c = tete;
    while (c != NULL) {
        fprintf(f, "%d;%s;%.2f;%d;%s;%d\n",
                c->identifiant, c->nom, c->prix_inscription, c->duree_reservation,
                niveauVersTexte(c->niveau), c->temps_tour);
        c = c->suivant;
    }
    fclose(f);
}

void chargerCategories(Categorie **tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "r");
    if (f == NULL) return;

    char ligne[TAILLE_LIGNE];
    char niveau[30];
    Categorie temp;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (lireLigneCompteur(ligne, &nextIdCategorie)) continue;

        int n = sscanf(ligne, "%d;%49[^;];%f;%d;%29[^;\n];%d",
                       &temp.identifiant, temp.nom, &temp.prix_inscription,
                       &temp.duree_reservation, niveau, &temp.temps_tour);
        if (n < 5) continue; // ligne vide ou invalide
        if (n == 5 || temp.temps_tour < 1) {
            // Ancien format (sans temps_tour) : un tour = toute la reservation
            temp.temps_tour = temp.duree_reservation;
        }
        temp.niveau = texteVersNiveau(niveau);

        if (temp.identifiant >= nextIdCategorie) {
            nextIdCategorie = temp.identifiant + 1;
        }
        Categorie *nouveau = (Categorie*)malloc(sizeof(Categorie));
        if (nouveau == NULL) break;
        *nouveau = temp;
        nouveau->suivant = NULL;

        if (*tete == NULL) *tete = nouveau;
        else {
            Categorie *c = *tete;
            while (c->suivant != NULL) c = c->suivant;
            c->suivant = nouveau;
        }
    }
    fclose(f);
}

void libererCategories(Categorie **tete) {
    Categorie *c = *tete;
    while (c != NULL) {
        Categorie *suiv = c->suivant;
        free(c);
        c = suiv;
    }
    *tete = NULL;
}

#include "categorie.h"

static int nextIdCategorie = 1;

static void saisirNiveauCategorie(char *dest) {
    int choix = lireEntier("Niveau (1. Debutant | 2. Intermediaire | 3. Expert) : ", 1, 3);
    if (choix == 1) strcpy(dest, "Debutant");
    else if (choix == 2) strcpy(dest, "Intermediaire");
    else strcpy(dest, "Expert");
}

// --- Fonctions unitaires sur un element ---
Categorie saisirCategorie(int id) {
    Categorie c;
    c.identifiant = id;
    lireChaine("Nom de la categorie : ", c.nom, sizeof(c.nom));
    c.prix_inscription = lireFlottant("Prix d'inscription (pieces > 0) : ", 0.01f, 100000.0f);
    c.duree_reservation = lireEntier("Duree de reservation (minutes >= 1) : ", 1, 1440);
    saisirNiveauCategorie(c.niveau);
    c.suivant = NULL;
    return c;
}

void afficherCategorie(Categorie c) {
    printf("Categorie #%d | Nom: %s | Prix: %.2f pieces | Duree: %d min | Niveau: %s\n",
           c.identifiant, c.nom, c.prix_inscription, c.duree_reservation, c.niveau);
}

void modifierUneCategorie(Categorie *c) {
    if (c == NULL) return;
    lireChaine("Nouveau nom : ", c->nom, sizeof(c->nom));
    c->prix_inscription = lireFlottant("Nouveau prix d'inscription (> 0) : ", 0.01f, 100000.0f);
    c->duree_reservation = lireEntier("Nouvelle duree de reservation (min >= 1) : ", 1, 1440);
    saisirNiveauCategorie(c->niveau);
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

void sauvegarderCategories(Categorie *tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "w");
    if (f == NULL) return;
    Categorie *c = tete;
    while (c != NULL) {
        fprintf(f, "%d;%s;%.2f;%d;%s\n",
                c->identifiant, c->nom, c->prix_inscription, c->duree_reservation, c->niveau);
        c = c->suivant;
    }
    fclose(f);
}

void chargerCategories(Categorie **tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "r");
    if (f == NULL) return;

    Categorie temp;
    while (fscanf(f, "%d;%49[^;];%f;%d;%29[^\n]\n",
                  &temp.identifiant, temp.nom, &temp.prix_inscription,
                  &temp.duree_reservation, temp.niveau) == 5) {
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

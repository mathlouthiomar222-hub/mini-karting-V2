#include "categorie.h"

static int nextIdCategorie = 1;

#define MSG_NIVEAU_CAT "Niveau (1. Debutant | 2. Intermediaire | 3. Expert) : "

int creerCategorie(int id, Categorie *out) {
    Categorie c;
    int ok = 0;

    c.identifiant = id;
    if (!lireChaine("Nom de la categorie : ", c.nom, sizeof(c.nom))) return 0;

    c.prix_inscription = lireMontant("Prix d'inscription (pieces > 0) : ", 0.01, 100000.0, &ok);
    if (!ok) return 0;

    c.duree_reservation = lireEntier("Duree maximale de reservation (minutes >= 1) : ", 1, 1440, &ok);
    if (!ok) return 0;

    c.temps_tour = lireEntier("Temps unitaire d'un tour (minutes, <= duree max) : ", 1, c.duree_reservation, &ok);
    if (!ok) return 0;

    c.niveau = saisirNiveau(MSG_NIVEAU_CAT, &ok);
    if (!ok) return 0;

    *out = c;
    return 1;
}

void afficherCategorie(const Categorie *c) {
    printf("Categorie #%d | Nom: %s | Prix: %.2f pieces | Duree max: %d min | Tour: %d min | Niveau: %s\n",
           c->identifiant, c->nom, c->prix_inscription, c->duree_reservation,
           c->temps_tour, niveauVersTexte(c->niveau));
}

int modifierUneCategorie(Categorie *c) {
    Categorie copie = *c;
    int ok = 0;

    if (!lireChaine("Nouveau nom : ", copie.nom, sizeof(copie.nom))) return 0;

    copie.prix_inscription = lireMontant("Nouveau prix d'inscription (> 0) : ", 0.01, 100000.0, &ok);
    if (!ok) return 0;

    copie.duree_reservation = lireEntier("Nouvelle duree maximale de reservation (min >= 1) : ", 1, 1440, &ok);
    if (!ok) return 0;

    copie.temps_tour = lireEntier("Nouveau temps unitaire d'un tour (min, <= duree max) : ", 1, copie.duree_reservation, &ok);
    if (!ok) return 0;

    copie.niveau = saisirNiveau(MSG_NIVEAU_CAT, &ok);
    if (!ok) return 0;

    *c = copie;
    return 1;
}

void afficherCategories(const Categorie tab[], int nb) {
    if (nb <= 0) {
        printf("Aucune categorie enregistree.\n");
        return;
    }
    printf("\n--- LISTE DES CATEGORIES ---\n");
    for (int i = 0; i < nb; i++) {
        afficherCategorie(&tab[i]);
    }
}

int chercherIndexCategorieParId(const Categorie tab[], int nb, int id) {
    for (int i = 0; i < nb; i++) {
        if (tab[i].identifiant == id) return i;
    }
    return -1;
}

int nomCategorieExiste(const Categorie tab[], int nb, const char *nom, int exclureId) {
    for (int i = 0; i < nb; i++) {
        if (tab[i].identifiant != exclureId && egalIgnoreCasse(tab[i].nom, nom)) {
            return 1;
        }
    }
    return 0;
}

void ajouterCategorie(Categorie tab[], int *nb) {
    Categorie c;
    if (*nb >= MAX_CATEGORIES) {
        printf("Erreur : capacite maximale (%d categories) atteinte.\n", MAX_CATEGORIES);
        return;
    }
    if (!creerCategorie(nextIdCategorie, &c)) return;

    if (nomCategorieExiste(tab, *nb, c.nom, -1)) {
        printf("Erreur : une categorie nommee '%s' existe deja.\n", c.nom);
        return;
    }

    nextIdCategorie++;
    tab[*nb] = c;
    (*nb)++;
    printf("Categorie #%d (%s) ajoutee avec succes.\n", c.identifiant, c.nom);
}

void afficherUneCategorie(const Categorie tab[], int nb) {
    int ok = 0;
    if (nb <= 0) {
        printf("Aucune categorie enregistree.\n");
        return;
    }
    int id = lireEntier("ID de la categorie : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexCategorieParId(tab, nb, id);
    if (idx < 0) {
        printf("Categorie introuvable.\n");
        return;
    }
    afficherCategorie(&tab[idx]);
}

void modifierCategorie(Categorie tab[], int nb) {
    int ok = 0;
    if (nb <= 0) {
        printf("Aucune categorie a modifier.\n");
        return;
    }
    afficherCategories(tab, nb);
    int id = lireEntier("ID de la categorie a modifier : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexCategorieParId(tab, nb, id);
    if (idx < 0) {
        printf("Categorie introuvable.\n");
        return;
    }
    Categorie sauvegarde = tab[idx];
    if (!modifierUneCategorie(&tab[idx])) return;

    if (nomCategorieExiste(tab, nb, tab[idx].nom, tab[idx].identifiant)) {
        printf("Erreur : une autre categorie porte deja le nom '%s'. Modification annulee.\n", tab[idx].nom);
        tab[idx] = sauvegarde;
        return;
    }
    printf("Categorie #%d modifiee avec succes.\n", tab[idx].identifiant);
}

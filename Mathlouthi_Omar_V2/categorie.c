#include "categorie.h"

static int nextIdCategorie = 1;

#define MESSAGE_NIVEAU_CAT "Niveau (1. Debutant | 2. Intermediaire | 3. Expert) : "

int saisirCategorie(int id, Categorie *out) {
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

    c.niveau = saisirNiveau(MESSAGE_NIVEAU_CAT, &ok);
    if (!ok) return 0;

    c.suivant = NULL;
    *out = c;
    return 1;
}

void afficherCategorie(const Categorie *c) {
    printf("Categorie #%d | Nom: %s | Prix: %.2f pieces | Duree max: %d min | Tour: %d min | Niveau: %s\n",
           c->identifiant, c->nom, c->prix_inscription, c->duree_reservation,
           c->temps_tour, niveauVersTexte(c->niveau));
}

int modifierUneCategorie(Categorie *c) {
    Categorie copie;
    int ok = 0;
    if (c == NULL) return 0;
    copie = *c;

    if (!lireChaine("Nouveau nom : ", copie.nom, sizeof(copie.nom))) return 0;

    copie.prix_inscription = lireMontant("Nouveau prix d'inscription (> 0) : ", 0.01, 100000.0, &ok);
    if (!ok) return 0;

    copie.duree_reservation = lireEntier("Nouvelle duree maximale de reservation (min >= 1) : ", 1, 1440, &ok);
    if (!ok) return 0;

    copie.temps_tour = lireEntier("Nouveau temps unitaire d'un tour (min, <= duree max) : ", 1, copie.duree_reservation, &ok);
    if (!ok) return 0;

    copie.niveau = saisirNiveau(MESSAGE_NIVEAU_CAT, &ok);
    if (!ok) return 0;

    *c = copie;
    return 1;
}

Categorie* chercherCategorieParId(Categorie *tete, int id) {
    Categorie *c = tete;
    while (c != NULL) {
        if (c->identifiant == id) return c;
        c = c->suivant;
    }
    return NULL;
}

int nomCategorieExiste(const Categorie *tete, const char *nom, int exclureId) {
    const Categorie *c = tete;
    while (c != NULL) {
        if (c->identifiant != exclureId && egalIgnoreCasse(c->nom, nom)) {
            return 1;
        }
        c = c->suivant;
    }
    return 0;
}

void ajouterCategorie(Categorie **tete) {
    Categorie temp;
    if (!saisirCategorie(nextIdCategorie, &temp)) return;

    if (nomCategorieExiste(*tete, temp.nom, -1)) {
        printf("Erreur : une categorie nommee '%s' existe deja.\n", temp.nom);
        return;
    }

    Categorie *nouveau = (Categorie*)malloc(sizeof(Categorie));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return;
    }
    *nouveau = temp;
    nouveau->suivant = NULL;
    nextIdCategorie++;

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Categorie *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        c->suivant = nouveau;
    }
    printf("Categorie #%d (%s) ajoutee avec succes.\n", nouveau->identifiant, nouveau->nom);
}

void afficherCategories(const Categorie *tete) {
    if (tete == NULL) {
        printf("Aucune categorie enregistree.\n");
        return;
    }
    printf("\n--- LISTE DES CATEGORIES ---\n");
    const Categorie *c = tete;
    while (c != NULL) {
        afficherCategorie(c);
        c = c->suivant;
    }
}

void afficherUneCategorie(const Categorie *tete) {
    int ok = 0;
    if (tete == NULL) {
        printf("Aucune categorie enregistree.\n");
        return;
    }
    int id = lireEntier("ID de la categorie : ", 1, INT_MAX, &ok);
    if (!ok) return;

    const Categorie *c = tete;
    while (c != NULL && c->identifiant != id) c = c->suivant;
    if (c == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }
    afficherCategorie(c);
}

void modifierCategorie(Categorie *tete, int (*peutModifierDuree)(void *ctx, int idCat), void *ctx) {
    int ok = 0;
    if (tete == NULL) {
        printf("Aucune categorie a modifier.\n");
        return;
    }
    afficherCategories(tete);
    int id = lireEntier("ID de la categorie a modifier : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Categorie *c = chercherCategorieParId(tete, id);
    if (c == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }
    if (peutModifierDuree != NULL && !peutModifierDuree(ctx, id)) {
        printf("Modification refusee : une course est actuellement 'en_cours' ou 'en_attente' sur cette categorie.\n");
        return;
    }

    Categorie sauvegarde = *c;
    if (!modifierUneCategorie(c)) return;

    if (nomCategorieExiste(tete, c->nom, c->identifiant)) {
        printf("Erreur : une autre categorie porte deja le nom '%s'. Modification annulee.\n", c->nom);
        *c = sauvegarde;
        return;
    }
    printf("Categorie #%d modifiee avec succes.\n", c->identifiant);
}

int sauvegarderCategories(const Categorie *tete) {
    const char *tmpPath = FICHIER_CATEGORIES ".tmp";
    FILE *f = fopen(tmpPath, "w");
    if (f == NULL) return 0;

    ecrireLigneCompteur(f, nextIdCategorie);
    const Categorie *c = tete;
    while (c != NULL) {
        fprintf(f, "%d;%s;%.2f;%d;%s;%d\n",
                c->identifiant, c->nom, c->prix_inscription, c->duree_reservation,
                niveauVersTexte(c->niveau), c->temps_tour);
        c = c->suivant;
    }
    int erreur = ferror(f);
    if (fclose(f) != 0 || erreur) {
        remove(tmpPath);
        return 0;
    }
    return remplacerFichierAtomique(tmpPath, FICHIER_CATEGORIES);
}

int chargerCategories(Categorie **tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "r");
    if (f == NULL) return 1; /* premier lancement : fichier absent autorise */

    char ligne[TAILLE_LIGNE];
    char niveau[30];
    Categorie temp;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        rognerFinLigne(ligne);
        if (ligne[0] == '\0') continue;
        if (lireLigneCompteur(ligne, &nextIdCategorie)) continue;

        int n = sscanf(ligne, "%d;%49[^;];%lf;%d;%29[^;];%d",
                       &temp.identifiant, temp.nom, &temp.prix_inscription,
                       &temp.duree_reservation, niveau, &temp.temps_tour);
        if (n < 5) continue;
        if (n == 5) {
            temp.temps_tour = temp.duree_reservation;
        }
        /* Validation stricte des invariants metier et anti division par zero */
        if (temp.identifiant < 1 || !isfinite(temp.prix_inscription) ||
            temp.prix_inscription <= 0.0 || temp.duree_reservation < 1 ||
            temp.duree_reservation > 1440 || temp.temps_tour < 1 ||
            temp.temps_tour > temp.duree_reservation) {
            continue;
        }
        if (chercherCategorieParId(*tete, temp.identifiant) != NULL) continue;

        temp.niveau = texteVersNiveau(niveau);

        if (temp.identifiant >= nextIdCategorie) {
            nextIdCategorie = temp.identifiant + 1;
        }
        Categorie *nouveau = (Categorie*)malloc(sizeof(Categorie));
        if (nouveau == NULL) {
            fclose(f);
            return 0;
        }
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
    return 1;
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

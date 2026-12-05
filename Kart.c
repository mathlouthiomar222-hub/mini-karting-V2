#include "Kart.h"

static int nextIdKart = 1;

// --- Fonctions unitaires sur un element ---
Kart saisirKart(int id, int idCat, float prixAchat) {
    Kart k;
    k.identifiant = id;
    k.id_categorie = idCat;
    k.prix = prixAchat;
    k.max_courses = lireEntier("Nombre max de courses avant revision (>= 1) : ", 1, 1000);
    k.cout_revision = lireFlottant("Cout d'une revision mecanique (pieces >= 0) : ", 0.0f, 100000.0f);
    k.compteur_courses = 0;
    strcpy(k.etat, "libre");
    k.course_en_cours = -1;
    k.date_disponibilite = time(NULL);
    k.suivant = NULL;
    return k;
}

void afficherKart(Kart k) {
    printf("Kart #%d | Cat: %d | Courses: %d/%d | Prix: %.2f | Rev: %.2f | Etat: %s\n",
           k.identifiant, k.id_categorie, k.compteur_courses, k.max_courses,
           k.prix, k.cout_revision, k.etat);
}

void modifierUnKart(Kart *k) {
    if (k == NULL) return;
    k->max_courses = lireEntier("Nouveau max_courses avant revision (>= 1) : ", 1, 1000);
    k->cout_revision = lireFlottant("Nouveau cout_revision (pieces >= 0) : ", 0.0f, 100000.0f);
    if (strcmp(k->etat, "libre") == 0 && k->compteur_courses >= k->max_courses) {
        strcpy(k->etat, "attente_revision");
    }
}

// --- Fonctions sur la liste chainee ---
Kart* chercherKartParId(Kart *tete, int id) {
    Kart *c = tete;
    while (c != NULL) {
        if (c->identifiant == id) return c;
        c = c->suivant;
    }
    return NULL;
}

Kart* chercherKartParCategorie(Kart *tete, int idCat) {
    Kart *c = tete;
    while (c != NULL) {
        if (c->id_categorie == idCat) return c;
        c = c->suivant;
    }
    return NULL;
}

void actualiserEtatsKarts(Kart *tete) {
    time_t maintenant = time(NULL);
    Kart *k = tete;
    while (k != NULL) {
        if (strcmp(k->etat, "en_course") == 0 && difftime(maintenant, k->date_disponibilite) >= 0) {
            k->course_en_cours = -1;
            if (k->compteur_courses >= k->max_courses) {
                strcpy(k->etat, "attente_revision");
            } else {
                strcpy(k->etat, "libre");
            }
        }
        k = k->suivant;
    }
}

void ajouterKart(Kart **tete, Categorie *categories, float *caisse) {
    if (categories == NULL) {
        printf("Erreur : creez d'abord au moins une categorie.\n");
        return;
    }

    afficherCategories(categories);
    int idCat = lireEntier("ID de la categorie associee a ce kart : ", 1, 1000000);

    if (chercherCategorieParId(categories, idCat) == NULL) {
        printf("Erreur : categorie introuvable.\n");
        return;
    }

    // Unicite 1 kart par categorie (Section 2.1 du CDC)
    if (chercherKartParCategorie(*tete, idCat) != NULL) {
        printf("Erreur : un kart est deja affecte a cette categorie (1 kart max par categorie).\n");
        return;
    }

    float prixAchat = lireFlottant("Prix d'achat du kart (pieces > 0) : ", 0.01f, 1000000.0f);
    if (*caisse < prixAchat) {
        printf("Fonds insuffisants dans la caisse (Solde : %.2f pieces).\n", *caisse);
        return;
    }

    Kart *nouveau = (Kart*)malloc(sizeof(Kart));
    if (nouveau == NULL) return;

    *nouveau = saisirKart(nextIdKart++, idCat, prixAchat);
    *caisse -= prixAchat;

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Kart *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        c->suivant = nouveau;
    }

    printf("Kart #%d achete et ajoute ! Nouveau solde caisse : %.2f pieces.\n",
           nouveau->identifiant, *caisse);
}

void afficherKarts(Kart *tete) {
    actualiserEtatsKarts(tete);
    if (tete == NULL) {
        printf("Aucun kart dans le parc.\n");
        return;
    }
    printf("\n--- PARC DES KARTS ---\n");
    Kart *k = tete;
    while (k != NULL) {
        afficherKart(*k);
        k = k->suivant;
    }
}

void afficherUnKart(Kart *tete) {
    actualiserEtatsKarts(tete);
    int id = lireEntier("ID du kart : ", 1, 1000000);
    Kart *k = chercherKartParId(tete, id);
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    afficherKart(*k);
}

void modifierKart(Kart *tete) {
    if (tete == NULL) {
        printf("Aucun kart a modifier.\n");
        return;
    }
    afficherKarts(tete);
    int id = lireEntier("ID du kart a modifier : ", 1, 1000000);
    Kart *k = chercherKartParId(tete, id);
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    modifierUnKart(k);
    printf("Kart #%d modifie avec succes.\n", k->identifiant);
}

void sauvegarderKarts(Kart *tete) {
    FILE *f = fopen(FICHIER_KARTS, "w");
    if (f == NULL) return;
    Kart *k = tete;
    while (k != NULL) {
        fprintf(f, "%d;%d;%d;%d;%.2f;%.2f;%s;%d;%ld\n",
                k->identifiant, k->id_categorie, k->max_courses, k->compteur_courses,
                k->prix, k->cout_revision, k->etat, k->course_en_cours, (long)k->date_disponibilite);
        k = k->suivant;
    }
    fclose(f);
}

void chargerKarts(Kart **tete) {
    FILE *f = fopen(FICHIER_KARTS, "r");
    if (f == NULL) return;

    Kart temp;
    long dateDispo;
    while (fscanf(f, "%d;%d;%d;%d;%f;%f;%24[^;];%d;%ld\n",
                  &temp.identifiant, &temp.id_categorie, &temp.max_courses, &temp.compteur_courses,
                  &temp.prix, &temp.cout_revision, temp.etat, &temp.course_en_cours, &dateDispo) == 9) {
        if (temp.identifiant >= nextIdKart) {
            nextIdKart = temp.identifiant + 1;
        }
        temp.date_disponibilite = (time_t)dateDispo;
        Kart *nouveau = (Kart*)malloc(sizeof(Kart));
        if (nouveau == NULL) break;
        *nouveau = temp;
        nouveau->suivant = NULL;

        if (*tete == NULL) *tete = nouveau;
        else {
            Kart *c = *tete;
            while (c->suivant != NULL) c = c->suivant;
            c->suivant = nouveau;
        }
    }
    fclose(f);
}

void libererKarts(Kart **tete) {
    Kart *c = *tete;
    while (c != NULL) {
        Kart *suiv = c->suivant;
        free(c);
        c = suiv;
    }
    *tete = NULL;
}

#include "Kart.h"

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

// Verifie si une course en cours est terminee selon time.h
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
    int idCat;
    printf("ID de la categorie associee a ce kart : ");
    scanf("%d", &idCat);
    viderBuffer();

    if (chercherCategorieParId(categories, idCat) == NULL) {
        printf("Erreur : categorie introuvable.\n");
        return;
    }

    // Verification 1 kart par categorie selon section 2.1 du CDC
    if (chercherKartParCategorie(*tete, idCat) != NULL) {
        printf("Attention : un kart est deja affecte a cette categorie.\n");
        return;
    }

    float prixAchat;
    printf("Prix d'achat du kart (pieces) : ");
    scanf("%f", &prixAchat);
    viderBuffer();

    if (*caisse < prixAchat) {
        printf("Fonds insuffisants dans la caisse (Solde : %.2f pieces).\n", *caisse);
        return;
    }

    Kart *nouveau = (Kart*)malloc(sizeof(Kart));
    if (nouveau == NULL) return;

    nouveau->id_categorie = idCat;
    nouveau->prix = prixAchat;

    printf("Nombre max de courses avant revision (ex: 5) : ");
    scanf("%d", &nouveau->max_courses);
    viderBuffer();

    printf("Cout d'une revision mecanique (pieces) : ");
    scanf("%f", &nouveau->cout_revision);
    viderBuffer();

    nouveau->compteur_courses = 0;
    strcpy(nouveau->etat, "libre");
    nouveau->course_en_cours = -1;
    nouveau->date_disponibilite = time(NULL);
    nouveau->suivant = NULL;

    // Deduction de la caisse
    *caisse -= prixAchat;

    // Auto-generation de l'identifiant
    if (*tete == NULL) {
        nouveau->identifiant = 1;
        *tete = nouveau;
    } else {
        Kart *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        nouveau->identifiant = c->identifiant + 1;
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
        printf("Kart #%d | Cat: %d | Courses: %d/%d | Prix: %.2f | Rev: %.2f | Etat: %s\n",
               k->identifiant, k->id_categorie, k->compteur_courses, k->max_courses,
               k->prix, k->cout_revision, k->etat);
        k = k->suivant;
    }
}

void afficherUnKart(Kart *tete) {
    actualiserEtatsKarts(tete);
    int id;
    printf("ID du kart : ");
    scanf("%d", &id);
    viderBuffer();

    Kart *k = chercherKartParId(tete, id);
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    printf("Kart #%d | Categorie: %d | Courses: %d/%d | Prix: %.2f | Cout Rev: %.2f | Etat: %s\n",
           k->identifiant, k->id_categorie, k->compteur_courses, k->max_courses,
           k->prix, k->cout_revision, k->etat);
}

void modifierKart(Kart *tete, Categorie *categories) {
    int id;
    printf("ID du kart a modifier : ");
    scanf("%d", &id);
    viderBuffer();

    Kart *k = chercherKartParId(tete, id);
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }

    printf("Nouveau max_courses (%d) : ", k->max_courses);
    scanf("%d", &k->max_courses);
    viderBuffer();

    printf("Nouveau cout_revision (%.2f) : ", k->cout_revision);
    scanf("%f", &k->cout_revision);
    viderBuffer();

    printf("Kart #%d modifie avec succes.\n", k->identifiant);
}

void supprimerKart(Kart **tete) {
    int id;
    printf("ID du kart a supprimer : ");
    scanf("%d", &id);
    viderBuffer();

    Kart *c = *tete, *prec = NULL;
    while (c != NULL && c->identifiant != id) {
        prec = c;
        c = c->suivant;
    }
    if (c == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    if (prec == NULL) *tete = c->suivant;
    else prec->suivant = c->suivant;

    free(c);
    printf("Kart #%d supprime.\n", id);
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

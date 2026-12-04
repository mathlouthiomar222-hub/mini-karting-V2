#include "kart.h"

void ajouterKart(Kart **tete, Categorie *listeCategories) {
    if (listeCategories == NULL) {
        printf("Impossible : creez d'abord au moins une categorie !\n");
        return;
    }

    int idCat;
    printf("ID de la categorie du kart : ");
    scanf("%d", &idCat);
    if (chercherCategorieParId(listeCategories, idCat) == NULL) {
        printf("Erreur : categorie %d introuvable.\n", idCat);
        return;
    }

    Kart *nouveau = (Kart*)malloc(sizeof(Kart));
    if (nouveau == NULL) return;

    nouveau->id_categorie = idCat;
    printf("Modele du kart : ");
    scanf(" %[^\n]", nouveau->modele);
    strcpy(nouveau->etat, "disponible");
    nouveau->suivant = NULL;

    if (*tete == NULL) {
        nouveau->numero = 1;
        *tete = nouveau;
    } else {
        Kart *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        nouveau->numero = c->numero + 1;
        c->suivant = nouveau;
    }
    printf("Kart ajoute (Numero : %d).\n", nouveau->numero);
}

void afficherKarts(Kart *tete) {
    if (tete == NULL) {
        printf("Aucun kart enregistre.\n");
        return;
    }
    for (Kart *c = tete; c != NULL; c = c->suivant) {
        printf("Kart #%d | Modele: %s | Cat ID: %d | Etat: %s\n",
               c->numero, c->modele, c->id_categorie, c->etat);
    }
}

Kart* chercherKartParNumero(Kart *tete, int num) {
    for (Kart *c = tete; c != NULL; c = c->suivant) {
        if (c->numero == num) return c;
    }
    return NULL;
}

void supprimerKart(Kart **tete, int num) {
    if (*tete == NULL) return;
    Kart *courant = *tete, *precedent = NULL;
    while (courant != NULL && courant->numero != num) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    if (precedent == NULL) *tete = courant->suivant;
    else precedent->suivant = courant->suivant;
    free(courant);
    printf("Kart supprime.\n");
}

void sauvegarderKarts(Kart *tete) {
    FILE *f = fopen(FICHIER_KARTS, "w");
    if (f == NULL) return;
    for (Kart *c = tete; c != NULL; c = c->suivant) {
        fprintf(f, "%d;%s;%d;%s\n", c->numero, c->modele, c->id_categorie, c->etat);
    }
    fclose(f);
}

void chargerKarts(Kart **tete) {
    FILE *f = fopen(FICHIER_KARTS, "r");
    if (f == NULL) return;
    Kart temp;
    while (fscanf(f, "%d;%49[^;];%d;%19[^\n]\n", &temp.numero, temp.modele, &temp.id_categorie, temp.etat) == 4) {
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
    while (*tete != NULL) {
        Kart *tmp = *tete;
        *tete = (*tete)->suivant;
        free(tmp);
    }
}

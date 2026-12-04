#include "pilote.h"

void ajouterPilote(Pilote **tete) {
    Pilote *nouveau = (Pilote*)malloc(sizeof(Pilote));
    if (nouveau == NULL) {
        printf("Erreur d'allocation memoire !\n");
        return;
    }

    printf("Nom du pilote : ");
    scanf(" %[^\n]", nouveau->nom);
    printf("Prenom du pilote : ");
    scanf(" %[^\n]", nouveau->prenom);
    printf("Age : ");
    scanf("%d", &nouveau->age);
    nouveau->suivant = NULL;

    if (*tete == NULL) {
        nouveau->matricule = 1;
        *tete = nouveau;
    } else {
        Pilote *courant = *tete;
        while (courant->suivant != NULL) courant = courant->suivant;
        nouveau->matricule = courant->matricule + 1;
        courant->suivant = nouveau;
    }
    printf("Pilote ajoute (Matricule : %d).\n", nouveau->matricule);
}

void afficherPilotes(Pilote *tete) {
    if (tete == NULL) {
        printf("Aucun pilote enregistre.\n");
        return;
    }
    Pilote *courant = tete;
    while (courant != NULL) {
        printf("Matricule: %d | %s %s | %d ans\n",
               courant->matricule, courant->nom, courant->prenom, courant->age);
        courant = courant->suivant;
    }
}

Pilote* chercherPiloteParMatricule(Pilote *tete, int mat) {
    Pilote *courant = tete;
    while (courant != NULL) {
        if (courant->matricule == mat) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

void supprimerPilote(Pilote **tete, int mat) {
    if (*tete == NULL) return;
    Pilote *courant = *tete, *precedent = NULL;

    while (courant != NULL && courant->matricule != mat) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }
    if (precedent == NULL) *tete = courant->suivant;
    else precedent->suivant = courant->suivant;

    free(courant);
    printf("Pilote supprime.\n");
}

void sauvegarderPilotes(Pilote *tete) {
    FILE *f = fopen(FICHIER_PILOTES, "w");
    if (f == NULL) return;
    for (Pilote *c = tete; c != NULL; c = c->suivant) {
        fprintf(f, "%d;%s;%s;%d\n", c->matricule, c->nom, c->prenom, c->age);
    }
    fclose(f);
}

void chargerPilotes(Pilote **tete) {
    FILE *f = fopen(FICHIER_PILOTES, "r");
    if (f == NULL) return;
    Pilote temp;
    while (fscanf(f, "%d;%49[^;];%49[^;];%d\n", &temp.matricule, temp.nom, temp.prenom, &temp.age) == 4) {
        Pilote *nouveau = (Pilote*)malloc(sizeof(Pilote));
        if (nouveau == NULL) break;
        *nouveau = temp;
        nouveau->suivant = NULL;
        if (*tete == NULL) *tete = nouveau;
        else {
            Pilote *c = *tete;
            while (c->suivant != NULL) c = c->suivant;
            c->suivant = nouveau;
        }
    }
    fclose(f);
}

void libererPilotes(Pilote **tete) {
    while (*tete != NULL) {
        Pilote *tmp = *tete;
        *tete = (*tete)->suivant;
        free(tmp);
    }
}

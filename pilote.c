#include "pilote.h"

Pilote* chercherPiloteParMatricule(Pilote *tete, int mat) {
    Pilote *c = tete;
    while (c != NULL) {
        if (c->matricule == mat) return c;
        c = c->suivant;
    }
    return NULL;
}

void ajouterPilote(Pilote **tete) {
    Pilote *nouveau = (Pilote*)malloc(sizeof(Pilote));
    if (nouveau == NULL) return;

    printf("Nom complet du pilote : ");
    fgets(nouveau->nom, sizeof(nouveau->nom), stdin);
    nouveau->nom[strcspn(nouveau->nom, "\n")] = '\0';

    printf("Niveau (Debutant / Intermediaire / Expert) : ");
    fgets(nouveau->niveau, sizeof(nouveau->niveau), stdin);
    nouveau->niveau[strcspn(nouveau->niveau, "\n")] = '\0';

    nouveau->nb_courses = 0;
    nouveau->suivant = NULL;

    // Auto-generation du matricule
    if (*tete == NULL) {
        nouveau->matricule = 1;
        *tete = nouveau;
    } else {
        Pilote *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        nouveau->matricule = c->matricule + 1;
        c->suivant = nouveau;
    }

    printf("Pilote #%d (%s) enregistre avec succes !\n", nouveau->matricule, nouveau->nom);
}

void afficherPilotes(Pilote *tete) {
    if (tete == NULL) {
        printf("Aucun pilote enregistre.\n");
        return;
    }
    printf("\n--- LISTE DES PILOTES ---\n");
    Pilote *c = tete;
    while (c != NULL) {
        printf("Matricule: %d | Nom: %-20s | Niveau: %-14s | Courses: %d\n",
               c->matricule, c->nom, c->niveau, c->nb_courses);
        c = c->suivant;
    }
}

void afficherUnPilote(Pilote *tete) {
    int mat;
    printf("Matricule du pilote : ");
    scanf("%d", &mat);
    viderBuffer();

    Pilote *p = chercherPiloteParMatricule(tete, mat);
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }
    printf("Matricule: %d | Nom: %s | Niveau: %s | Courses effectuees: %d\n",
           p->matricule, p->nom, p->niveau, p->nb_courses);
}

void modifierPilote(Pilote *tete) {
    int mat;
    printf("Matricule du pilote a modifier : ");
    scanf("%d", &mat);
    viderBuffer();

    Pilote *p = chercherPiloteParMatricule(tete, mat);
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }

    printf("Nouveau nom (%s) : ", p->nom);
    fgets(p->nom, sizeof(p->nom), stdin);
    p->nom[strcspn(p->nom, "\n")] = '\0';

    printf("Nouveau niveau (%s) : ", p->niveau);
    fgets(p->niveau, sizeof(p->niveau), stdin);
    p->niveau[strcspn(p->niveau, "\n")] = '\0';

    printf("Pilote #%d modifie avec succes.\n", p->matricule);
}

void supprimerPilote(Pilote **tete) {
    int mat;
    printf("Matricule du pilote a supprimer : ");
    scanf("%d", &mat);
    viderBuffer();

    Pilote *c = *tete, *prec = NULL;
    while (c != NULL && c->matricule != mat) {
        prec = c;
        c = c->suivant;
    }
    if (c == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }
    if (prec == NULL) *tete = c->suivant;
    else prec->suivant = c->suivant;

    free(c);
    printf("Pilote #%d supprime.\n", mat);
}

void sauvegarderPilotes(Pilote *tete) {
    FILE *f = fopen(FICHIER_PILOTES, "w");
    if (f == NULL) return;
    Pilote *c = tete;
    while (c != NULL) {
        fprintf(f, "%d;%s;%s;%d\n", c->matricule, c->nom, c->niveau, c->nb_courses);
        c = c->suivant;
    }
    fclose(f);
}

void chargerPilotes(Pilote **tete) {
    FILE *f = fopen(FICHIER_PILOTES, "r");
    if (f == NULL) return;

    Pilote temp;
    while (fscanf(f, "%d;%59[^;];%29[^;];%d\n",
                  &temp.matricule, temp.nom, temp.niveau, &temp.nb_courses) == 4) {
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
    Pilote *c = *tete;
    while (c != NULL) {
        Pilote *suiv = c->suivant;
        free(c);
        c = suiv;
    }
    *tete = NULL;
}

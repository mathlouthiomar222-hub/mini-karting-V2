#include "course.h"

void ajouterCourse(Course **tete, Pilote *pilotes, Kart *karts, Categorie *categories) {
    int mat, numKart, idCat;
    printf("Matricule du pilote : ");
    scanf("%d", &mat);
    if (chercherPiloteParMatricule(pilotes, mat) == NULL) {
        printf("Erreur : pilote introuvable.\n");
        return;
    }

    printf("Numero du kart : ");
    scanf("%d", &numKart);
    Kart *k = chercherKartParNumero(karts, numKart);
    if (k == NULL || strcmp(k->etat, "disponible") != 0) {
        printf("Erreur : kart introuvable ou indisponible.\n");
        return;
    }

    printf("ID de la categorie : ");
    scanf("%d", &idCat);
    if (chercherCategorieParId(categories, idCat) == NULL) {
        printf("Erreur : categorie introuvable.\n");
        return;
    }

    Course *nouveau = (Course*)malloc(sizeof(Course));
    if (nouveau == NULL) return;

    nouveau->matricule_pilote = mat;
    nouveau->numero_kart = numKart;
    nouveau->id_categorie = idCat;
    strcpy(nouveau->statut, "en_attente");

    // Date automatique du système avec <time.h>
    time_t maintenant = time(NULL);
    struct tm *t = localtime(&maintenant);
    strftime(nouveau->date, sizeof(nouveau->date), "%d/%m/%Y %H:%M", t);

    nouveau->suivant = NULL;

    if (*tete == NULL) {
        nouveau->identifiant = 1;
        *tete = nouveau;
    } else {
        Course *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        nouveau->identifiant = c->identifiant + 1;
        c->suivant = nouveau;
    }
    printf("Course #%d planifiee le %s.\n", nouveau->identifiant, nouveau->date);
}

void afficherCourses(Course *tete) {
    if (tete == NULL) {
        printf("Aucune course enregistree.\n");
        return;
    }
    for (Course *c = tete; c != NULL; c = c->suivant) {
        printf("Course #%d | Pilote: %d | Kart: %d | Cat: %d | Date: %s | Statut: %s\n",
               c->identifiant, c->matricule_pilote, c->numero_kart, c->id_categorie, c->date, c->statut);
    }
}

Course* chercherCourseParId(Course *tete, int id) {
    for (Course *c = tete; c != NULL; c = c->suivant) {
        if (c->identifiant == id) return c;
    }
    return NULL;
}

void supprimerCourse(Course **tete, int id) {
    if (*tete == NULL) return;
    Course *courant = *tete, *precedent = NULL;
    while (courant != NULL && courant->identifiant != id) {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) {
        printf("Course introuvable.\n");
        return;
    }
    if (precedent == NULL) *tete = courant->suivant;
    else precedent->suivant = courant->suivant;
    free(courant);
    printf("Course supprimee.\n");
}

void sauvegarderCourses(Course *tete) {
    FILE *f = fopen(FICHIER_COURSES, "w");
    if (f == NULL) return;
    for (Course *c = tete; c != NULL; c = c->suivant) {
        fprintf(f, "%d;%d;%d;%d;%s;%s\n",
                c->identifiant, c->matricule_pilote, c->numero_kart, c->id_categorie, c->date, c->statut);
    }
    fclose(f);
}

void chargerCourses(Course **tete) {
    FILE *f = fopen(FICHIER_COURSES, "r");
    if (f == NULL) return;
    Course temp;
    while (fscanf(f, "%d;%d;%d;%d;%19[^;];%19[^\n]\n",
                  &temp.identifiant, &temp.matricule_pilote, &temp.numero_kart, &temp.id_categorie, temp.date, temp.statut) == 6) {
        Course *nouveau = (Course*)malloc(sizeof(Course));
        if (nouveau == NULL) break;
        *nouveau = temp;
        nouveau->suivant = NULL;
        if (*tete == NULL) *tete = nouveau;
        else {
            Course *c = *tete;
            while (c->suivant != NULL) c = c->suivant;
            c->suivant = nouveau;
        }
    }
    fclose(f);
}

void libererCourses(Course **tete) {
    while (*tete != NULL) {
        Course *tmp = *tete;
        *tete = (*tete)->suivant;
        free(tmp);
    }
}

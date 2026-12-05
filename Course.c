#include "Course.h"

static int nextIdCourse = 1;

// --- Fonctions unitaires sur un element ---
Course saisirCourse(int id, int matPilote, int idCat, const char *etatInitial) {
    Course c;
    c.identifiant = id;
    c.matricule_pilote = matPilote;
    c.id_categorie = idCat;
    strcpy(c.etat, etatInitial);

    time_t maintenant = time(NULL);
    struct tm *t = localtime(&maintenant);
    strftime(c.date_creation, sizeof(c.date_creation), "%d/%m/%Y %H:%M", t);
    c.suivant = NULL;
    return c;
}

void afficherCourse(Course c) {
    printf("Course #%d | Pilote: #%d | Cat: #%d | Date: %s | Etat: %s\n",
           c.identifiant, c.matricule_pilote, c.id_categorie, c.date_creation, c.etat);
}

void modifierUneCourse(Course *c, Pilote *pilotes) {
    if (c == NULL) return;
    if (strcmp(c->etat, "en_cours") == 0) {
        printf("Impossible de modifier manuellement une course actuellement 'en_cours'.\n");
        return;
    }
    int choix = lireEntier("Nouvel etat (1. en_attente | 2. realisee) : ", 1, 2);
    if (choix == 1) {
        strcpy(c->etat, "en_attente");
    } else {
        if (strcmp(c->etat, "realisee") != 0) {
            Pilote *p = chercherPiloteParMatricule(pilotes, c->matricule_pilote);
            if (p != NULL) p->nb_courses++;
        }
        strcpy(c->etat, "realisee");
    }
}

// --- Fonctions sur la liste chainee ---
Course* chercherCourseParId(Course *tete, int id) {
    Course *c = tete;
    while (c != NULL) {
        if (c->identifiant == id) return c;
        c = c->suivant;
    }
    return NULL;
}

Course* creerCourse(Course **tete, int matPilote, int idCat, const char *etatInitial) {
    Course *nouveau = (Course*)malloc(sizeof(Course));
    if (nouveau == NULL) return NULL;

    *nouveau = saisirCourse(nextIdCourse++, matPilote, idCat, etatInitial);

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Course *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        c->suivant = nouveau;
    }
    return nouveau;
}

void afficherCourses(Course *tete) {
    if (tete == NULL) {
        printf("Aucune course enregistree.\n");
        return;
    }
    printf("\n--- LISTE DES COURSES / INSCRIPTIONS ---\n");
    Course *c = tete;
    while (c != NULL) {
        afficherCourse(*c);
        c = c->suivant;
    }
}

void afficherUneCourse(Course *tete) {
    int id = lireEntier("ID de la course : ", 1, 1000000);
    Course *c = chercherCourseParId(tete, id);
    if (c == NULL) {
        printf("Course introuvable.\n");
        return;
    }
    afficherCourse(*c);
}

void modifierCourse(Course *tete, Pilote *pilotes) {
    if (tete == NULL) {
        printf("Aucune course a modifier.\n");
        return;
    }
    afficherCourses(tete);
    int id = lireEntier("ID de la course a modifier : ", 1, 1000000);
    Course *c = chercherCourseParId(tete, id);
    if (c == NULL) {
        printf("Course introuvable.\n");
        return;
    }
    modifierUneCourse(c, pilotes);
    printf("Course #%d mise a jour.\n", c->identifiant);
}

void supprimerCourse(Course **tete) {
    if (*tete == NULL) {
        printf("Aucune course a supprimer.\n");
        return;
    }
    afficherCourses(*tete);
    int id = lireEntier("ID de la course a supprimer : ", 1, 1000000);

    Course *c = *tete, *prec = NULL;
    while (c != NULL && c->identifiant != id) {
        prec = c;
        c = c->suivant;
    }
    if (c == NULL) {
        printf("Course introuvable.\n");
        return;
    }
    if (strcmp(c->etat, "en_course") == 0) {
        printf("Suppression refusee : cette course est actuellement 'en_course'.\n");
        return;
    }
    if (prec == NULL) *tete = c->suivant;
    else prec->suivant = c->suivant;

    free(c);
    printf("Course #%d supprimee.\n", id);
}

void sauvegarderCourses(Course *tete) {
    FILE *f = fopen(FICHIER_COURSES, "w");
    if (f == NULL) return;
    Course *c = tete;
    while (c != NULL) {
        fprintf(f, "%d;%d;%d;%s;%s\n",
                c->identifiant, c->matricule_pilote, c->id_categorie, c->etat, c->date_creation);
        c = c->suivant;
    }
    fclose(f);
}

void chargerCourses(Course **tete) {
    FILE *f = fopen(FICHIER_COURSES, "r");
    if (f == NULL) return;

    Course temp;
    while (fscanf(f, "%d;%d;%d;%19[^;];%29[^\n]\n",
                  &temp.identifiant, &temp.matricule_pilote, &temp.id_categorie,
                  temp.etat, temp.date_creation) == 5) {
        if (temp.identifiant >= nextIdCourse) {
            nextIdCourse = temp.identifiant + 1;
        }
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
    Course *c = *tete;
    while (c != NULL) {
        Course *suiv = c->suivant;
        free(c);
        c = suiv;
    }
    *tete = NULL;
}

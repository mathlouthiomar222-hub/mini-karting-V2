#include "Course.h"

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

    nouveau->matricule_pilote = matPilote;
    nouveau->id_categorie = idCat;
    strcpy(nouveau->etat, etatInitial);

    time_t maintenant = time(NULL);
    struct tm *t = localtime(&maintenant);
    strftime(nouveau->date_creation, sizeof(nouveau->date_creation), "%d/%m/%Y %H:%M", t);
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
        printf("Course #%d | Pilote: #%d | Cat: #%d | Date: %s | Etat: %s\n",
               c->identifiant, c->matricule_pilote, c->id_categorie, c->date_creation, c->etat);
        c = c->suivant;
    }
}

void afficherUneCourse(Course *tete) {
    int id;
    printf("ID de la course : ");
    scanf("%d", &id);
    viderBuffer();

    Course *c = chercherCourseParId(tete, id);
    if (c == NULL) {
        printf("Course introuvable.\n");
        return;
    }
    printf("Course #%d | Pilote: #%d | Categorie: #%d | Date: %s | Etat: %s\n",
           c->identifiant, c->matricule_pilote, c->id_categorie, c->date_creation, c->etat);
}

void modifierCourse(Course *tete, Pilote *pilotes, Categorie *categories) {
    int id;
    printf("ID de la course a modifier : ");
    scanf("%d", &id);
    viderBuffer();

    Course *c = chercherCourseParId(tete, id);
    if (c == NULL) {
        printf("Course introuvable.\n");
        return;
    }

    printf("Nouvel etat (en_attente / en_cours / realisee) [actuel: %s] : ", c->etat);
    fgets(c->etat, sizeof(c->etat), stdin);
    c->etat[strcspn(c->etat, "\n")] = '\0';

    printf("Course #%d mise a jour.\n", c->identifiant);
}

void supprimerCourse(Course **tete) {
    int id;
    printf("ID de la course a supprimer : ");
    scanf("%d", &id);
    viderBuffer();

    Course *c = *tete, *prec = NULL;
    while (c != NULL && c->identifiant != id) {
        prec = c;
        c = c->suivant;
    }
    if (c == NULL) {
        printf("Course introuvable.\n");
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

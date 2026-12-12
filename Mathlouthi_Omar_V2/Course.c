#include "Course.h"

static int nextIdCourse = 1;

Course saisirCourse(int id, int matPilote, int idCat, int nbTours, EtatCourse etatInitial) {
    Course c;
    c.identifiant = id;
    c.matricule_pilote = matPilote;
    c.id_categorie = idCat;
    c.nb_tours = nbTours;
    c.etat = etatInitial;
    formaterDateCourante(c.date_creation, sizeof(c.date_creation));
    c.suivant = NULL;
    return c;
}

void afficherCourse(const Course *c) {
    printf("Course #%d | Pilote: #%d | Cat: #%d | Tours: %d | Date: %s | Etat: %s\n",
           c->identifiant, c->matricule_pilote, c->id_categorie,
           c->nb_tours, c->date_creation, etatCourseVersTexte(c->etat));
}

int modifierUneCourse(Course *c, Categorie *categories, Pilote *pilotes, Kart *karts) {
    int ok = 0;
    if (c == NULL) return 0;

    if (c->etat != EN_ATTENTE) {
        printf("Modification refusee : seule une course 'en_attente' peut etre modifiee (etat actuel : '%s').\n",
               etatCourseVersTexte(c->etat));
        return 0;
    }

    Pilote *p = chercherPiloteParMatricule(pilotes, c->matricule_pilote);
    if (p == NULL) {
        printf("Erreur : pilote associe introuvable.\n");
        return 0;
    }

    afficherCategories(categories);
    int idCat = lireEntier("Nouvel ID de categorie : ", 1, INT_MAX, &ok);
    if (!ok) return 0;

    Categorie *cat = chercherCategorieParId(categories, idCat);
    if (cat == NULL) {
        printf("Categorie introuvable.\n");
        return 0;
    }
    if (p->niveau < cat->niveau) {
        printf("Coherence refusee : niveau du pilote (%s) inferieur a la categorie (%s).\n",
               niveauVersTexte(p->niveau), niveauVersTexte(cat->niveau));
        return 0;
    }
    if (chercherKartParCategorie(karts, idCat) == NULL) {
        printf("Erreur : aucun kart n'est affecte a cette categorie.\n");
        return 0;
    }

    int maxTours = cat->duree_reservation / cat->temps_tour;
    if (maxTours < 1) maxTours = 1;
    char msg[120];
    snprintf(msg, sizeof(msg), "Nouveau nombre de tours (1 a %d, %d min/tour) : ", maxTours, cat->temps_tour);
    int nbTours = lireEntier(msg, 1, maxTours, &ok);
    if (!ok) return 0;

    c->id_categorie = idCat;
    c->nb_tours = nbTours;
    return 1;
}

Course* chercherCourseParId(Course *tete, int id) {
    Course *c = tete;
    while (c != NULL) {
        if (c->identifiant == id) return c;
        c = c->suivant;
    }
    return NULL;
}

Course* creerCourse(Course **tete, int matPilote, int idCat, int nbTours, EtatCourse etatInitial) {
    Course *nouveau = (Course*)malloc(sizeof(Course));
    if (nouveau == NULL) return NULL;

    *nouveau = saisirCourse(nextIdCourse++, matPilote, idCat, nbTours, etatInitial);

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Course *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        c->suivant = nouveau;
    }
    return nouveau;
}

void afficherCourses(const Course *tete) {
    if (tete == NULL) {
        printf("Aucune course enregistree.\n");
        return;
    }
    printf("\n--- LISTE DES COURSES / INSCRIPTIONS ---\n");
    const Course *c = tete;
    while (c != NULL) {
        afficherCourse(c);
        c = c->suivant;
    }
}

void afficherUneCourse(const Course *tete) {
    int ok = 0;
    if (tete == NULL) {
        printf("Aucune course enregistree.\n");
        return;
    }
    int id = lireEntier("ID de la course : ", 1, INT_MAX, &ok);
    if (!ok) return;

    const Course *c = tete;
    while (c != NULL && c->identifiant != id) c = c->suivant;
    if (c == NULL) {
        printf("Course introuvable.\n");
        return;
    }
    afficherCourse(c);
}

void modifierCourse(Course *tete, Categorie *categories, Pilote *pilotes, Kart *karts) {
    int ok = 0;
    if (tete == NULL) {
        printf("Aucune course a modifier.\n");
        return;
    }
    afficherCourses(tete);
    int id = lireEntier("ID de la course a modifier : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Course *c = chercherCourseParId(tete, id);
    if (c == NULL) {
        printf("Course introuvable.\n");
        return;
    }
    if (modifierUneCourse(c, categories, pilotes, karts)) {
        printf("Course #%d mise a jour.\n", c->identifiant);
    }
}

void supprimerCourse(Course **tete) {
    int ok = 0;
    if (*tete == NULL) {
        printf("Aucune course a supprimer.\n");
        return;
    }
    afficherCourses(*tete);
    int id = lireEntier("ID de la course a supprimer : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Course *c = *tete, *prec = NULL;
    while (c != NULL && c->identifiant != id) {
        prec = c;
        c = c->suivant;
    }
    if (c == NULL) {
        printf("Course introuvable.\n");
        return;
    }
    if (c->etat == EN_COURS) {
        printf("Suppression refusee : cette course est actuellement 'en_cours'.\n");
        return;
    }
    if (prec == NULL) *tete = c->suivant;
    else prec->suivant = c->suivant;

    free(c);
    printf("Course #%d supprimee.\n", id);
}

int sauvegarderCourses(const Course *tete) {
    const char *tmpPath = FICHIER_COURSES ".tmp";
    FILE *f = fopen(tmpPath, "w");
    if (f == NULL) return 0;

    ecrireLigneCompteur(f, nextIdCourse);
    const Course *c = tete;
    while (c != NULL) {
        fprintf(f, "%d;%d;%d;%s;%s;%d\n",
                c->identifiant, c->matricule_pilote, c->id_categorie,
                etatCourseVersTexte(c->etat), c->date_creation, c->nb_tours);
        c = c->suivant;
    }
    int erreur = ferror(f);
    if (fclose(f) != 0 || erreur) {
        remove(tmpPath);
        return 0;
    }
    return remplacerFichierAtomique(tmpPath, FICHIER_COURSES);
}

int chargerCourses(Course **tete) {
    FILE *f = fopen(FICHIER_COURSES, "r");
    if (f == NULL) return 1;

    char ligne[TAILLE_LIGNE];
    char etat[20];
    Course temp;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        rognerFinLigne(ligne);
        if (ligne[0] == '\0') continue;
        if (lireLigneCompteur(ligne, &nextIdCourse)) continue;

        int n = sscanf(ligne, "%d;%d;%d;%19[^;];%29[^;];%d",
                       &temp.identifiant, &temp.matricule_pilote, &temp.id_categorie,
                       etat, temp.date_creation, &temp.nb_tours);
        if (n < 5) continue;
        if (n == 5) temp.nb_tours = 0;

        if (temp.identifiant < 1 || temp.matricule_pilote < 1 ||
            temp.id_categorie < 1 || temp.nb_tours < 0 || temp.nb_tours > 1440) {
            continue;
        }
        if (chercherCourseParId(*tete, temp.identifiant) != NULL) continue;

        temp.etat = texteVersEtatCourse(etat);

        if (temp.identifiant >= nextIdCourse) {
            nextIdCourse = temp.identifiant + 1;
        }
        Course *nouveau = (Course*)malloc(sizeof(Course));
        if (nouveau == NULL) {
            fclose(f);
            return 0;
        }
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
    return 1;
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

#include "Course.h"

static int nextIdCourse = 1;

Course creerCourseElement(int id, int matPilote, int idCat, int nbTours, EtatCourse etatInitial) {
    Course c;
    c.identifiant = id;
    c.matricule_pilote = matPilote;
    c.id_categorie = idCat;
    c.nb_tours = nbTours;
    c.etat = etatInitial;
    formaterDateCourante(c.date_creation, sizeof(c.date_creation));
    return c;
}

void afficherCourse(const Course *c) {
    printf("Course #%d | Pilote: #%d | Cat: #%d | Tours: %d | Date: %s | Etat: %s\n",
           c->identifiant, c->matricule_pilote, c->id_categorie,
           c->nb_tours, c->date_creation, etatCourseVersTexte(c->etat));
}

int modifierUneCourse(Course *c, const Categorie categories[], int nbCategories,
                      const Pilote pilotes[], int nbPilotes) {
    int ok = 0;
    if (c->etat != EN_ATTENTE) {
        printf("Modification refusee : seule une course 'en_attente' peut etre modifiee (etat actuel : '%s').\n",
               etatCourseVersTexte(c->etat));
        return 0;
    }

    int idxPilote = chercherIndexPiloteParMatricule(pilotes, nbPilotes, c->matricule_pilote);
    if (idxPilote < 0) {
        printf("Erreur : pilote associe introuvable.\n");
        return 0;
    }

    afficherCategories(categories, nbCategories);
    int idCat = lireEntier("Nouvel ID de categorie : ", 1, INT_MAX, &ok);
    if (!ok) return 0;

    int idxCat = chercherIndexCategorieParId(categories, nbCategories, idCat);
    if (idxCat < 0) {
        printf("Categorie introuvable.\n");
        return 0;
    }
    if (pilotes[idxPilote].niveau < categories[idxCat].niveau) {
        printf("Coherence refusee : le niveau du pilote (%s) est inferieur a celui de la categorie (%s).\n",
               niveauVersTexte(pilotes[idxPilote].niveau), niveauVersTexte(categories[idxCat].niveau));
        return 0;
    }

    int maxTours = categories[idxCat].duree_reservation / categories[idxCat].temps_tour;
    if (maxTours < 1) maxTours = 1;
    char msg[120];
    snprintf(msg, sizeof(msg), "Nouveau nombre de tours (1 a %d) : ", maxTours);
    int nbTours = lireEntier(msg, 1, maxTours, &ok);
    if (!ok) return 0;

    c->id_categorie = idCat;
    c->nb_tours = nbTours;
    return 1;
}

void afficherCourses(const Course tab[], int nb) {
    if (nb <= 0) {
        printf("Aucune course enregistree.\n");
        return;
    }
    printf("\n--- LISTE DES COURSES ---\n");
    for (int i = 0; i < nb; i++) {
        afficherCourse(&tab[i]);
    }
}

int chercherIndexCourseParId(const Course tab[], int nb, int id) {
    for (int i = 0; i < nb; i++) {
        if (tab[i].identifiant == id) return i;
    }
    return -1;
}

void ajouterCourse(Course tab[], int *nb,
                   const Pilote pilotes[], int nbPilotes,
                   const Categorie categories[], int nbCategories,
                   const Kart karts[], int nbKarts) {
    int ok = 0;
    if (*nb >= MAX_COURSES) {
        printf("Erreur : capacite maximale (%d courses) atteinte.\n", MAX_COURSES);
        return;
    }
    if (nbPilotes <= 0 || nbCategories <= 0) {
        printf("Erreur : il faut au moins un pilote et une categorie.\n");
        return;
    }

    afficherPilotes(pilotes, nbPilotes);
    int mat = lireEntier("Matricule du pilote : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idxPilote = chercherIndexPiloteParMatricule(pilotes, nbPilotes, mat);
    if (idxPilote < 0) {
        printf("Pilote introuvable.\n");
        return;
    }

    for (int i = 0; i < *nb; i++) {
        if (tab[i].matricule_pilote == mat && (tab[i].etat == EN_ATTENTE || tab[i].etat == EN_COURS)) {
            printf("Erreur : ce pilote a deja une course active ou en attente (#%d).\n", tab[i].identifiant);
            return;
        }
    }

    afficherCategories(categories, nbCategories);
    int idCat = lireEntier("ID de la categorie demandee : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idxCat = chercherIndexCategorieParId(categories, nbCategories, idCat);
    if (idxCat < 0) {
        printf("Categorie introuvable.\n");
        return;
    }

    if (pilotes[idxPilote].niveau < categories[idxCat].niveau) {
        printf("Inscription refusee : niveau du pilote (%s) inferieur a la categorie (%s).\n",
               niveauVersTexte(pilotes[idxPilote].niveau), niveauVersTexte(categories[idxCat].niveau));
        return;
    }

    if (chercherIndexKartParCategorie(karts, nbKarts, idCat) < 0) {
        printf("Erreur : aucun kart n'est affecte a cette categorie.\n");
        return;
    }

    int maxTours = categories[idxCat].duree_reservation / categories[idxCat].temps_tour;
    if (maxTours < 1) maxTours = 1;
    char msg[120];
    snprintf(msg, sizeof(msg), "Nombre de tours (1 a %d) : ", maxTours);
    int nbTours = lireEntier(msg, 1, maxTours, &ok);
    if (!ok) return;

    Course c = creerCourseElement(nextIdCourse++, mat, idCat, nbTours, EN_ATTENTE);
    tab[*nb] = c;
    (*nb)++;
    printf("Course #%d ajoutee (etat : en_attente).\n", c.identifiant);
}

void afficherUneCourse(const Course tab[], int nb) {
    int ok = 0;
    if (nb <= 0) {
        printf("Aucune course enregistree.\n");
        return;
    }
    int id = lireEntier("ID de la course : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexCourseParId(tab, nb, id);
    if (idx < 0) {
        printf("Course introuvable.\n");
        return;
    }
    afficherCourse(&tab[idx]);
}

void modifierCourse(Course tab[], int nb,
                    const Categorie categories[], int nbCategories,
                    const Pilote pilotes[], int nbPilotes) {
    int ok = 0;
    if (nb <= 0) {
        printf("Aucune course a modifier.\n");
        return;
    }
    afficherCourses(tab, nb);
    int id = lireEntier("ID de la course a modifier : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexCourseParId(tab, nb, id);
    if (idx < 0) {
        printf("Course introuvable.\n");
        return;
    }
    if (modifierUneCourse(&tab[idx], categories, nbCategories, pilotes, nbPilotes)) {
        printf("Course #%d modifiee avec succes.\n", tab[idx].identifiant);
    }
}

void supprimerCourse(Course tab[], int *nb) {
    int ok = 0;
    if (*nb <= 0) {
        printf("Aucune course a supprimer.\n");
        return;
    }
    afficherCourses(tab, *nb);
    int id = lireEntier("ID de la course a supprimer : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexCourseParId(tab, *nb, id);
    if (idx < 0) {
        printf("Course introuvable.\n");
        return;
    }
    if (tab[idx].etat == EN_COURS) {
        printf("Suppression refusee : cette course est actuellement 'en_cours'.\n");
        return;
    }
    for (int i = idx; i < *nb - 1; i++) {
        tab[i] = tab[i + 1];
    }
    (*nb)--;
    printf("Course #%d supprimee avec succes.\n", id);
}

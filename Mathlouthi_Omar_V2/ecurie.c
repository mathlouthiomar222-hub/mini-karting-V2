#include "ecurie.h"

typedef struct {
    Course *courses;
} ContexteVerification;

static int categorieSansCourseActive(void *ctx, int idCat) {
    ContexteVerification *v = (ContexteVerification*)ctx;
    Course *c = v->courses;
    while (c != NULL) {
        if (c->id_categorie == idCat && (c->etat == EN_COURS || c->etat == EN_ATTENTE)) {
            return 0;
        }
        c = c->suivant;
    }
    return 1;
}

static int piloteSansCourseActive(void *ctx, int matPilote) {
    ContexteVerification *v = (ContexteVerification*)ctx;
    Course *c = v->courses;
    while (c != NULL) {
        if (c->matricule_pilote == matPilote && (c->etat == EN_COURS || c->etat == EN_ATTENTE)) {
            return 0;
        }
        c = c->suivant;
    }
    return 1;
}

int sauvegarderCaisse(const StatsFinancieres *fin) {
    const char *tmpPath = FICHIER_CAISSE ".tmp";
    FILE *f = fopen(tmpPath, "w");
    if (f == NULL) return 0;

    fprintf(f, "%.2f;%.2f;%.2f;%.2f\n",
            fin->solde, fin->total_recettes,
            fin->total_achats_karts, fin->total_revisions);

    int erreur = ferror(f);
    if (fclose(f) != 0 || erreur) {
        remove(tmpPath);
        return 0;
    }
    return remplacerFichierAtomique(tmpPath, FICHIER_CAISSE);
}

void chargerCaisse(StatsFinancieres *fin) {
    fin->solde = CAPITAL_INITIAL;
    fin->total_recettes = 0.0;
    fin->total_achats_karts = 0.0;
    fin->total_revisions = 0.0;

    FILE *f = fopen(FICHIER_CAISSE, "r");
    if (f == NULL) return;

    char ligne[TAILLE_LIGNE];
    if (fgets(ligne, sizeof(ligne), f) != NULL) {
        double s = 0.0, r = 0.0, a = 0.0, rev = 0.0;
        int n = sscanf(ligne, "%lf;%lf;%lf;%lf", &s, &r, &a, &rev);
        if (n >= 1 && isfinite(s) && s >= 0.0) {
            fin->solde = s;
        }
        if (n == 4 && isfinite(r) && r >= 0.0 &&
            isfinite(a) && a >= 0.0 && isfinite(rev) && rev >= 0.0) {
            fin->total_recettes = r;
            fin->total_achats_karts = a;
            fin->total_revisions = rev;
        }
    }
    fclose(f);
}

void reconcilierDonneesApresChargement(Categorie *categories, Pilote *pilotes, Kart *karts, Course *courses) {
    (void)pilotes;
    Kart *k = karts;
    while (k != NULL) {
        if (chercherCategorieParId(categories, k->id_categorie) == NULL) {
            printf("Avertissement : Kart #%d reference une categorie inexistante (#%d).\n",
                   k->identifiant, k->id_categorie);
        }
        if (k->etat == EN_COURSE) {
            Course *c = chercherCourseParId(courses, k->course_en_cours);
            if (c == NULL || c->etat != EN_COURS || c->id_categorie != k->id_categorie) {
                k->course_en_cours = -1;
                k->etat = (k->compteur_courses >= k->max_courses) ? ATTENTE_REVISION : LIBRE;
            }
        }
        k = k->suivant;
    }

    Course *c = courses;
    while (c != NULL) {
        if (c->etat == EN_COURS) {
            Kart *kartCat = chercherKartParCategorie(karts, c->id_categorie);
            if (kartCat == NULL || kartCat->etat != EN_COURSE || kartCat->course_en_cours != c->identifiant) {
                printf("Reconciliation : course orpheline #%d remise en 'en_attente'.\n", c->identifiant);
                c->etat = EN_ATTENTE;
            }
        }
        c = c->suivant;
    }
}

/* --- Suppressions avec controle strict d'integrite referentielle --- */
void supprimerCategorieSecurisee(Categorie **categories, Kart *karts, Course *courses) {
    int ok = 0;
    if (*categories == NULL) {
        printf("Aucune categorie a supprimer.\n");
        return;
    }
    afficherCategories(*categories);
    int id = lireEntier("ID de la categorie a supprimer : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Categorie *cat = *categories, *prec = NULL;
    while (cat != NULL && cat->identifiant != id) {
        prec = cat;
        cat = cat->suivant;
    }
    if (cat == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }
    if (chercherKartParCategorie(karts, id) != NULL) {
        printf("Suppression refusee : un kart est encore affecte a cette categorie.\n");
        return;
    }
    Course *c = courses;
    while (c != NULL) {
        if (c->id_categorie == id) {
            printf("Suppression refusee : cette categorie est referencee par la course #%d.\n", c->identifiant);
            return;
        }
        c = c->suivant;
    }

    if (prec == NULL) *categories = cat->suivant;
    else prec->suivant = cat->suivant;
    free(cat);
    printf("Categorie #%d supprimee avec succes.\n", id);
}

void supprimerPiloteSecurise(Pilote **pilotes, Course *courses) {
    int ok = 0;
    if (*pilotes == NULL) {
        printf("Aucun pilote a supprimer.\n");
        return;
    }
    afficherPilotes(*pilotes);
    int mat = lireEntier("Matricule du pilote a supprimer : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Pilote *p = *pilotes, *prec = NULL;
    while (p != NULL && p->matricule != mat) {
        prec = p;
        p = p->suivant;
    }
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }
    Course *c = courses;
    while (c != NULL) {
        if (c->matricule_pilote == mat) {
            printf("Suppression refusee : ce pilote est inscrit dans la course #%d (%s).\n",
                   c->identifiant, etatCourseVersTexte(c->etat));
            return;
        }
        c = c->suivant;
    }

    if (prec == NULL) *pilotes = p->suivant;
    else prec->suivant = p->suivant;
    free(p);
    printf("Pilote #%d supprime avec succes.\n", mat);
}

void supprimerKartSecurise(Kart **karts, Course *courses) {
    int ok = 0;
    if (*karts == NULL) {
        printf("Aucun kart a supprimer.\n");
        return;
    }
    afficherKarts(*karts);
    int id = lireEntier("ID du kart a supprimer : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Kart *k = *karts, *prec = NULL;
    while (k != NULL && k->identifiant != id) {
        prec = k;
        k = k->suivant;
    }
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    if (k->etat == EN_COURSE) {
        printf("Suppression refusee : ce kart est actuellement 'en_course'.\n");
        return;
    }
    if (k->etat == REVISION) {
        printf("Suppression refusee : ce kart est actuellement en 'revision'.\n");
        return;
    }
    Course *c = courses;
    while (c != NULL) {
        if (c->id_categorie == k->id_categorie && c->etat == EN_ATTENTE) {
            printf("Suppression refusee : la course #%d est 'en_attente' sur la categorie de ce kart.\n", c->identifiant);
            return;
        }
        c = c->suivant;
    }

    if (prec == NULL) *karts = k->suivant;
    else prec->suivant = k->suivant;
    free(k);
    printf("Kart #%d supprime avec succes.\n", id);
}

/* --- Logique metier & temps reel --- */
static int dureeCourseMinutes(const Course *c, const Categorie *cat) {
    int duree;
    if (c->nb_tours > 0) {
        long long prod = (long long)c->nb_tours * (long long)cat->temps_tour;
        if (prod > cat->duree_reservation) {
            duree = cat->duree_reservation;
        } else if (prod < 1) {
            duree = 1;
        } else {
            duree = (int)prod;
        }
        return duree;
    }
    return (cat->duree_reservation >= 1) ? cat->duree_reservation : 1;
}

static void demarrerCourse(Course *c, Kart *k, const Categorie *cat, time_t debut, StatsFinancieres *fin) {
    int dureeMin = dureeCourseMinutes(c, cat);
    c->etat = EN_COURS;
    k->etat = EN_COURSE;
    k->course_en_cours = c->identifiant;
    k->compteur_courses++;
    k->date_disponibilite = debut + (time_t)dureeMin * 60;
    fin->solde += cat->prix_inscription;
    fin->total_recettes += cat->prix_inscription;
}

static Course* piloteEnCourse(Course *courses, int matPilote) {
    Course *c = courses;
    while (c != NULL) {
        if (c->matricule_pilote == matPilote && c->etat == EN_COURS) return c;
        c = c->suivant;
    }
    return NULL;
}

static Course* premiereCourseEnAttenteEligible(Course *courses, int idCat) {
    Course *c = courses;
    while (c != NULL) {
        if (c->etat == EN_ATTENTE && c->id_categorie == idCat &&
            piloteEnCourse(courses, c->matricule_pilote) == NULL) {
            return c;
        }
        c = c->suivant;
    }
    return NULL;
}

static int executerRevision(Kart *k, StatsFinancieres *fin) {
    if (fin->solde + 1e-6 < k->cout_revision) {
        printf("Fonds insuffisants pour la revision (Cout: %.2f | Caisse: %.2f).\n",
               k->cout_revision, fin->solde);
        return 0;
    }
    fin->solde -= k->cout_revision;
    if (fin->solde < 0.0) fin->solde = 0.0;
    fin->total_revisions += k->cout_revision;

    k->compteur_courses = 0;
    k->etat = REVISION;
    k->date_disponibilite = time(NULL) + (time_t)DUREE_REVISION_MIN * 60;

    printf("Revision du Kart #%d lancee (-%.2f pieces) !\n", k->identifiant, k->cout_revision);
    printf("Compteur remis a 0 | Etat: REVISION pendant %d min, puis LIBRE | Nouveau solde caisse : %.2f pieces.\n",
           DUREE_REVISION_MIN, fin->solde);
    return 1;
}

int actualiserSysteme(Categorie *categories, Pilote *pilotes, Kart *karts, Course *courses, StatsFinancieres *fin) {
    time_t maintenant = time(NULL);
    int demarrees = 0;

    /* Traitement chronologique de toutes les fins de courses et revisions echues */
    for (;;) {
        Kart *bestK = NULL;
        Kart *k = karts;
        while (k != NULL) {
            if ((k->etat == EN_COURSE || k->etat == REVISION) &&
                difftime(maintenant, k->date_disponibilite) >= 0.0) {
                if (bestK == NULL || difftime(k->date_disponibilite, bestK->date_disponibilite) < 0.0) {
                    bestK = k;
                }
            }
            k = k->suivant;
        }
        if (bestK == NULL) break;

        time_t tEvent = bestK->date_disponibilite;
        if (bestK->etat == EN_COURSE) {
            Course *c = chercherCourseParId(courses, bestK->course_en_cours);
            if (c != NULL && c->etat == EN_COURS) {
                c->etat = REALISEE;
                Pilote *p = chercherPiloteParMatricule(pilotes, c->matricule_pilote);
                if (p != NULL) p->nb_courses++;
            }
            bestK->course_en_cours = -1;
            bestK->etat = (bestK->compteur_courses >= bestK->max_courses) ? ATTENTE_REVISION : LIBRE;
        } else {
            bestK->etat = LIBRE;
        }

        /* Lancer les courses en attente eligibles a l'instant exact tEvent */
        k = karts;
        while (k != NULL) {
            if (k->etat == LIBRE && k->compteur_courses < k->max_courses) {
                Course *c = premiereCourseEnAttenteEligible(courses, k->id_categorie);
                Categorie *cat = chercherCategorieParId(categories, k->id_categorie);
                if (c != NULL && cat != NULL) {
                    demarrerCourse(c, k, cat, tEvent, fin);
                    demarrees++;
                }
            }
            k = k->suivant;
        }
    }

    /* Passe finale sur les karts deja libres pour d'eventuelles courses en attente eligibles */
    Kart *k = karts;
    while (k != NULL) {
        if (k->etat == LIBRE && k->compteur_courses < k->max_courses) {
            Course *c = premiereCourseEnAttenteEligible(courses, k->id_categorie);
            Categorie *cat = chercherCategorieParId(categories, k->id_categorie);
            if (c != NULL && cat != NULL) {
                demarrerCourse(c, k, cat, maintenant, fin);
                demarrees++;
            }
        }
        k = k->suivant;
    }

    return demarrees;
}

void validerInscription(Course **courses, Pilote *pilotes, Categorie *categories, Kart *karts, StatsFinancieres *fin) {
    int ok = 0;
    if (pilotes == NULL || categories == NULL) {
        printf("Erreur : il faut au moins un pilote et une categorie.\n");
        return;
    }

    afficherPilotes(pilotes);
    int mat = lireEntier("Matricule du pilote : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Pilote *p = chercherPiloteParMatricule(pilotes, mat);
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }

    afficherCategories(categories);
    int idCat = lireEntier("ID de la categorie demandee : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Categorie *cat = chercherCategorieParId(categories, idCat);
    if (cat == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }

    /* Coherence stricte du niveau (CDC 3.1.1) */
    if (p->niveau < cat->niveau) {
        printf("Inscription refusee : niveau du pilote (%s) insuffisant pour la categorie '%s' (%s).\n",
               niveauVersTexte(p->niveau), cat->nom, niveauVersTexte(cat->niveau));
        return;
    }

    Kart *k = chercherKartParCategorie(karts, idCat);
    if (k == NULL) {
        printf("Erreur : aucun kart n'est affecte a cette categorie.\n");
        return;
    }

    int maxTours = cat->duree_reservation / cat->temps_tour;
    if (maxTours < 1) maxTours = 1;
    char message[140];
    snprintf(message, sizeof(message), "Nombre de tours (1 a %d, %d min par tour, %d min max) : ",
             maxTours, cat->temps_tour, cat->duree_reservation);
    int nbTours = lireEntier(message, 1, maxTours, &ok);
    if (!ok) return;
    int duree = nbTours * cat->temps_tour;

    /* CDC 2.1 / 4.3.1 : Si le kart est en attente de revision, proposer la revision avant la course */
    if (k->etat == ATTENTE_REVISION || (k->etat == LIBRE && k->compteur_courses >= k->max_courses)) {
        k->etat = ATTENTE_REVISION;
        printf("Kart #%d en attente de revision (%d/%d courses, cout : %.2f pieces).\n",
               k->identifiant, k->compteur_courses, k->max_courses, k->cout_revision);
        int faireRev = lireEntier("Effectuer la revision maintenant ? (1. Oui | 0. Non, mettre en attente) : ", 0, 1, &ok);
        if (!ok) return;
        if (faireRev == 1) {
            executerRevision(k, fin);
        }
        Course *c = creerCourse(courses, mat, idCat, nbTours, EN_ATTENTE);
        if (c == NULL) {
            printf("Erreur : memoire insuffisante pour enregistrer l'inscription.\n");
            return;
        }
        printf("Inscription #%d enregistree 'en_attente' (%d tours, %d min).\n",
               c->identifiant, nbTours, duree);
        return;
    }

    if (k->etat == REVISION || k->etat == EN_COURSE) {
        printf("Kart #%d indisponible (%s) ! Temps restant estime : %d minute(s).\n",
               k->identifiant, etatKartVersTexte(k->etat), minutesRestantes(k->date_disponibilite));
        Course *c = creerCourse(courses, mat, idCat, nbTours, EN_ATTENTE);
        if (c == NULL) {
            printf("Erreur : memoire insuffisante pour enregistrer l'inscription.\n");
            return;
        }
        printf("Inscription #%d placee 'en_attente' (%d tours, %d min). "
               "Elle demarrera automatiquement des disponibilite du kart.\n",
               c->identifiant, nbTours, duree);
        return;
    }

    /* Si le kart est libre mais que le pilote conduit deja un autre kart, mettre en attente */
    Course *courseActivePilote = piloteEnCourse(*courses, mat);
    if (courseActivePilote != NULL) {
        Course *c = creerCourse(courses, mat, idCat, nbTours, EN_ATTENTE);
        if (c == NULL) {
            printf("Erreur : memoire insuffisante pour enregistrer l'inscription.\n");
            return;
        }
        printf("Pilote #%d est deja en course (#%d) sur un autre kart.\n",
               mat, courseActivePilote->identifiant);
        printf("Inscription #%d placee 'en_attente' (%d tours, %d min). "
               "Elle demarrera des que le pilote et le kart seront libres.\n",
               c->identifiant, nbTours, duree);
        return;
    }

    /* Kart libre et pilote libre : preparation + lancement immediat (CDC 4.3.1) */
    Course *c = creerCourse(courses, mat, idCat, nbTours, EN_ATTENTE);
    if (c == NULL) {
        printf("Erreur : memoire insuffisante pour enregistrer la course.\n");
        return;
    }
    printf("Lancement de la preparation du Kart #%d pour la categorie '%s'...\n",
           k->identifiant, cat->nom);
    demarrerCourse(c, k, cat, time(NULL), fin);

    printf("Course #%d LANCEE avec Kart #%d : %d tours x %d min = %d min !\n",
           c->identifiant, k->identifiant, nbTours, cat->temps_tour, duree);
    printf("Encaissement : +%.2f pieces | Nouveau solde caisse : %.2f pieces.\n",
           cat->prix_inscription, fin->solde);
}

void lancerCoursesEnAttente(Course *courses, Pilote *pilotes, Categorie *categories, Kart *karts, StatsFinancieres *fin) {
    int lancees = actualiserSysteme(categories, pilotes, karts, courses, fin);
    if (lancees > 0) {
        printf("%d course(s) en attente demarree(s). Nouveau solde caisse : %.2f pieces.\n",
               lancees, fin->solde);
    }

    int enAttente = 0;
    Course *c = courses;
    while (c != NULL) {
        if (c->etat == EN_ATTENTE) {
            Kart *k = chercherKartParCategorie(karts, c->id_categorie);
            if (enAttente == 0) printf("\n--- FILE D'ATTENTE ---\n");
            enAttente++;
            printf("Course #%d (Pilote #%d, Cat #%d) : ", c->identifiant, c->matricule_pilote, c->id_categorie);
            if (k == NULL) {
                printf("aucun kart dans cette categorie.\n");
            } else if (k->etat == EN_COURSE) {
                printf("Kart #%d en course, libre dans %d min.\n", k->identifiant, minutesRestantes(k->date_disponibilite));
            } else if (k->etat == REVISION) {
                printf("Kart #%d en revision, libre dans %d min.\n", k->identifiant, minutesRestantes(k->date_disponibilite));
            } else if (k->etat == ATTENTE_REVISION) {
                printf("Kart #%d en attente de revision : reviser le kart.\n", k->identifiant);
            } else {
                printf("Kart #%d libre, en attente de disponibilite du pilote #%d.\n", k->identifiant, c->matricule_pilote);
            }
        }
        c = c->suivant;
    }
    if (lancees == 0 && enAttente == 0) {
        printf("Aucune course en attente.\n");
    }
}

void reviserKart(Kart *karts, StatsFinancieres *fin) {
    int ok = 0;
    if (karts == NULL) {
        printf("Aucun kart disponible.\n");
        return;
    }

    int nbEligibles = 0;
    Kart *k = karts;
    while (k != NULL) {
        if (k->etat == ATTENTE_REVISION || (k->etat == LIBRE && k->compteur_courses > 0)) {
            if (nbEligibles == 0) printf("\n--- KARTS ELIGIBLES A LA REVISION ---\n");
            afficherKart(k);
            nbEligibles++;
        }
        k = k->suivant;
    }
    if (nbEligibles == 0) {
        printf("Aucun kart ne necessite de revision actuellement.\n");
        return;
    }

    int id = lireEntier("ID du kart a reviser : ", 1, INT_MAX, &ok);
    if (!ok) return;

    k = chercherKartParId(karts, id);
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    if (k->etat != ATTENTE_REVISION && !(k->etat == LIBRE && k->compteur_courses > 0)) {
        printf("Revision refusee : le kart #%d est '%s' avec %d/%d courses.\n",
               k->identifiant, etatKartVersTexte(k->etat), k->compteur_courses, k->max_courses);
        return;
    }
    executerRevision(k, fin);
}

void simulerAvancementTemps(Kart *karts) {
    int ok = 0;
    if (karts == NULL) {
        printf("Aucun kart dans le parc.\n");
        return;
    }
    int min = lireEntier("Minutes a simuler (1 a 1440) : ", 1, 1440, &ok);
    if (!ok) return;

    Kart *k = karts;
    while (k != NULL) {
        if (k->etat == EN_COURSE || k->etat == REVISION) {
            k->date_disponibilite -= (time_t)min * 60;
        }
        k->date_ajout -= (time_t)min * 60;
        k = k->suivant;
    }
    printf("Horloge simulee avancee de %d minute(s).\n", min);
}

void consulterEtatEcurie(const Categorie *categories, const Pilote *pilotes, const Kart *karts, const Course *courses, const StatsFinancieres *fin) {
    printf("\n================ ETAT GLOBAL DE L'ECURIE ================\n");
    printf("Solde Caisse : %.2f pieces\n", fin->solde);
    afficherCategories(categories);
    afficherKarts(karts);
    afficherPilotes(pilotes);
    afficherCourses(courses);
}

void afficherClassementPilotes(const Pilote *pilotes) {
    int count = 0;
    const Pilote *p = pilotes;
    while (p != NULL) {
        count++;
        p = p->suivant;
    }

    printf("\n=========== CLASSEMENT DES PILOTES (BONUS) ===========\n");
    if (count == 0) {
        printf("Aucun pilote enregistre.\n");
        return;
    }

    const Pilote **tab = (const Pilote**)malloc((size_t)count * sizeof(const Pilote*));
    if (tab == NULL) {
        printf("Erreur : memoire insuffisante pour trier le classement.\n");
        return;
    }
    p = pilotes;
    for (int i = 0; i < count; i++) {
        tab[i] = p;
        p = p->suivant;
    }

    /* Tri decroissant par nb_courses, puis matricule croissant */
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (tab[j]->nb_courses > tab[i]->nb_courses ||
                (tab[j]->nb_courses == tab[i]->nb_courses && tab[j]->matricule < tab[i]->matricule)) {
                const Pilote *tmp = tab[i];
                tab[i] = tab[j];
                tab[j] = tmp;
            }
        }
    }

    for (int i = 0; i < count; i++) {
        printf("  #%d | %s (Matricule #%d, %s) : %d course(s)\n",
               i + 1, tab[i]->nom, tab[i]->matricule,
               niveauVersTexte(tab[i]->niveau), tab[i]->nb_courses);
    }
    free(tab);
}

void afficherStatistiquesEcurie(const Categorie *categories, const Pilote *pilotes, const Kart *karts, const Course *courses, const StatsFinancieres *fin) {
    int totalCourses = 0, realisees = 0, enCours = 0, enAttente = 0;
    int totalMinutesPiste = 0;
    const Course *c = courses;
    while (c != NULL) {
        totalCourses++;
        if (c->etat == REALISEE) realisees++;
        else if (c->etat == EN_COURS) enCours++;
        else enAttente++;

        if (c->etat == REALISEE || c->etat == EN_COURS) {
            const Categorie *cat = categories;
            while (cat != NULL && cat->identifiant != c->id_categorie) cat = cat->suivant;
            if (cat != NULL) {
                totalMinutesPiste += (c->nb_tours > 0) ? (c->nb_tours * cat->temps_tour) : cat->duree_reservation;
            }
        }
        c = c->suivant;
    }

    printf("\n================ STATISTIQUES DE L'ECURIE (BONUS) ================\n");
    printf("Solde actuel de la caisse   : %.2f pieces\n", fin->solde);
    printf("Recettes totales (courses)  : +%.2f pieces\n", fin->total_recettes);
    printf("Depenses achats de karts    : -%.2f pieces\n", fin->total_achats_karts);
    printf("Depenses revisions karts    : -%.2f pieces\n", fin->total_revisions);
    printf("Resultat net (hors capital) : %.2f pieces\n",
           fin->total_recettes - fin->total_achats_karts - fin->total_revisions);
    printf("Inscriptions                : %d total (Realisees: %d | En cours: %d | En attente: %d)\n",
           totalCourses, realisees, enCours, enAttente);

    printf("\n--- Taux d'occupation reel et part d'activite des karts ---\n");
    if (karts == NULL) {
        printf("Aucun kart dans le parc.\n");
    } else {
        time_t maintenant = time(NULL);
        int coursesActivesOuFinies = realisees + enCours;
        const Kart *k = karts;
        while (k != NULL) {
            int nbCat = 0;
            int minKart = 0;
            const Categorie *cat = categories;
            while (cat != NULL && cat->identifiant != k->id_categorie) cat = cat->suivant;

            c = courses;
            while (c != NULL) {
                if (c->id_categorie == k->id_categorie && (c->etat == REALISEE || c->etat == EN_COURS)) {
                    nbCat++;
                    if (cat != NULL) {
                        minKart += (c->nb_tours > 0) ? (c->nb_tours * cat->temps_tour) : cat->duree_reservation;
                    }
                }
                c = c->suivant;
            }
            double dureeServiceMin = difftime(maintenant, k->date_ajout) / 60.0;
            if (dureeServiceMin < (double)minKart) dureeServiceMin = (double)minKart;
            if (dureeServiceMin < 1.0) dureeServiceMin = 1.0;

            double tauxOccupation = (minKart > 0) ? (100.0 * (double)minKart / dureeServiceMin) : 0.0;
            if (tauxOccupation > 100.0) tauxOccupation = 100.0;

            double partTempsParc = (totalMinutesPiste > 0)
                                   ? (100.0 * (double)minKart / (double)totalMinutesPiste)
                                   : 0.0;
            double partCoursesParc = (coursesActivesOuFinies > 0)
                                     ? (100.0 * (double)nbCat / (double)coursesActivesOuFinies)
                                     : 0.0;

            printf("  Kart #%d (Cat #%d, %s) : %d course(s) | %d min | Taux d'occupation: %.1f%% (%.0f min service) | Part parc: %.1f%% (courses: %.1f%%) | Usure: %d/%d\n",
                   k->identifiant, k->id_categorie, etatKartVersTexte(k->etat),
                   nbCat, minKart, tauxOccupation, dureeServiceMin,
                   partTempsParc, partCoursesParc, k->compteur_courses, k->max_courses);
            k = k->suivant;
        }
    }

    afficherClassementPilotes(pilotes);
}

/* --- Menus --- */
static void menuCategories(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, StatsFinancieres *fin) {
    int choix = 0, ok = 0;
    ContexteVerification ctx = { *courses };
    do {
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);
        nettoyerEcran();
        printf("+--------------------------------------------------+\n");
        printf("|              GESTION DES CATEGORIES              |\n");
        printf("+--------------------------------------------------+\n");
        printf("|  1. Ajouter une categorie                        |\n");
        printf("|  2. Afficher toutes les categories               |\n");
        printf("|  3. Afficher une categorie (par ID)              |\n");
        printf("|  4. Modifier une categorie                       |\n");
        printf("|  5. Supprimer une categorie                      |\n");
        printf("|  0. Retour au menu principal                     |\n");
        printf("+--------------------------------------------------+\n");
        choix = lireEntier("Votre choix : ", 0, 5, &ok);
        if (!ok || arretDemande()) break;
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);
        ctx.courses = *courses;

        switch (choix) {
            case 1: ajouterCategorie(categories); pauseConsole(); break;
            case 2: afficherCategories(*categories); pauseConsole(); break;
            case 3: afficherUneCategorie(*categories); pauseConsole(); break;
            case 4: modifierCategorie(*categories, categorieSansCourseActive, &ctx); pauseConsole(); break;
            case 5: supprimerCategorieSecurisee(categories, *karts, *courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0 && !arretDemande());
}

static void menuKarts(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, StatsFinancieres *fin) {
    int choix = 0, ok = 0;
    do {
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);
        nettoyerEcran();
        printf("+--------------------------------------------------+\n");
        printf("|            GESTION DES KARTS & REVISIONS         |\n");
        printf("+--------------------------------------------------+\n");
        printf("|  1. Acheter / Ajouter un kart                    |\n");
        printf("|  2. Afficher tous les karts                      |\n");
        printf("|  3. Afficher un kart (par ID)                    |\n");
        printf("|  4. Modifier un kart                             |\n");
        printf("|  5. Reviser un kart                              |\n");
        printf("|  6. Supprimer un kart                            |\n");
        printf("|  0. Retour au menu principal                     |\n");
        printf("+--------------------------------------------------+\n");
        choix = lireEntier("Votre choix : ", 0, 6, &ok);
        if (!ok || arretDemande()) break;
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);

        switch (choix) {
            case 1: ajouterKart(karts, *categories, fin); pauseConsole(); break;
            case 2: afficherKarts(*karts); pauseConsole(); break;
            case 3: afficherUnKart(*karts); pauseConsole(); break;
            case 4: modifierKart(*karts); pauseConsole(); break;
            case 5: reviserKart(*karts, fin); pauseConsole(); break;
            case 6: supprimerKartSecurise(karts, *courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0 && !arretDemande());
}

static void menuPilotes(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, StatsFinancieres *fin) {
    int choix = 0, ok = 0;
    ContexteVerification ctx = { *courses };
    do {
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);
        nettoyerEcran();
        printf("+--------------------------------------------------+\n");
        printf("|                GESTION DES PILOTES               |\n");
        printf("+--------------------------------------------------+\n");
        printf("|  1. Ajouter un pilote                            |\n");
        printf("|  2. Afficher tous les pilotes                    |\n");
        printf("|  3. Afficher un pilote (par matricule)           |\n");
        printf("|  4. Modifier un pilote                           |\n");
        printf("|  5. Supprimer un pilote                          |\n");
        printf("|  0. Retour au menu principal                     |\n");
        printf("+--------------------------------------------------+\n");
        choix = lireEntier("Votre choix : ", 0, 5, &ok);
        if (!ok || arretDemande()) break;
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);
        ctx.courses = *courses;

        switch (choix) {
            case 1: ajouterPilote(pilotes); pauseConsole(); break;
            case 2: afficherPilotes(*pilotes); pauseConsole(); break;
            case 3: afficherUnPilote(*pilotes); pauseConsole(); break;
            case 4: modifierPilote(*pilotes, piloteSansCourseActive, &ctx); pauseConsole(); break;
            case 5: supprimerPiloteSecurise(pilotes, *courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0 && !arretDemande());
}

static void menuCourses(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, StatsFinancieres *fin) {
    int choix = 0, ok = 0;
    do {
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);
        nettoyerEcran();
        printf("+--------------------------------------------------+\n");
        printf("|         GESTION DES COURSES & INSCRIPTIONS       |\n");
        printf("+--------------------------------------------------+\n");
        printf("|  1. Valider une inscription (Lancer course)      |\n");
        printf("|  2. Lancer / voir les courses en attente         |\n");
        printf("|  3. Afficher toutes les courses                  |\n");
        printf("|  4. Afficher une course (par ID)                 |\n");
        printf("|  5. Modifier une course (en attente)             |\n");
        printf("|  6. Supprimer une course                         |\n");
        printf("|  7. Simuler avancement du temps (test CDC 4.3.2) |\n");
        printf("|  0. Retour au menu principal                     |\n");
        printf("+--------------------------------------------------+\n");
        choix = lireEntier("Votre choix : ", 0, 7, &ok);
        if (!ok || arretDemande()) break;
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);

        switch (choix) {
            case 1: validerInscription(courses, *pilotes, *categories, *karts, fin); pauseConsole(); break;
            case 2: lancerCoursesEnAttente(*courses, *pilotes, *categories, *karts, fin); pauseConsole(); break;
            case 3: afficherCourses(*courses); pauseConsole(); break;
            case 4: afficherUneCourse(*courses); pauseConsole(); break;
            case 5: modifierCourse(*courses, *categories, *pilotes, *karts); pauseConsole(); break;
            case 6: supprimerCourse(courses); pauseConsole(); break;
            case 7:
                simulerAvancementTemps(*karts);
                actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);
                pauseConsole();
                break;
            case 0: break;
        }
    } while (choix != 0 && !arretDemande());
}

void menuPrincipal(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, StatsFinancieres *fin) {
    int choix = 0, ok = 0;
    do {
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);
        nettoyerEcran();
        printf("====================================================\n");
        printf("       GESTION ECURIE KARTING  |  V2 DYNAMIQUE      \n");
        printf("       Solde Caisse : %.2f pieces                  \n", fin->solde);
        printf("====================================================\n");
        printf("  1. Gerer les categories\n");
        printf("  2. Gerer les karts & revisions\n");
        printf("  3. Gerer les pilotes\n");
        printf("  4. Gerer les courses & inscriptions\n");
        printf("  5. Consulter l'etat de l'ecurie\n");
        printf("  6. Statistiques & Classement (Bonus)\n");
        printf("----------------------------------------------------\n");
        printf("  0. Sauvegarder et Quitter\n");
        printf("====================================================\n");
        choix = lireEntier("Votre choix : ", 0, 6, &ok);
        if (!ok || arretDemande()) break;
        actualiserSysteme(*categories, *pilotes, *karts, *courses, fin);

        switch (choix) {
            case 1: menuCategories(categories, pilotes, karts, courses, fin); break;
            case 2: menuKarts(categories, pilotes, karts, courses, fin); break;
            case 3: menuPilotes(categories, pilotes, karts, courses, fin); break;
            case 4: menuCourses(categories, pilotes, karts, courses, fin); break;
            case 5: consulterEtatEcurie(*categories, *pilotes, *karts, *courses, fin); pauseConsole(); break;
            case 6: afficherStatistiquesEcurie(*categories, *pilotes, *karts, *courses, fin); pauseConsole(); break;
            case 0: printf("Sauvegarde des donnees et liberation memoire...\n"); break;
        }
    } while (choix != 0 && !arretDemande());
}

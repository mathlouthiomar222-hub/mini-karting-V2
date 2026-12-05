#include "ecurie.h"

void nettoyerEcran() {
    fflush(stdout);
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void sauvegarderCaisse(float caisse) {
    FILE *f = fopen(FICHIER_CAISSE, "w");
    if (f == NULL) return;
    fprintf(f, "%.2f\n", caisse);
    fclose(f);
}

void chargerCaisse(float *caisse) {
    FILE *f = fopen(FICHIER_CAISSE, "r");
    if (f == NULL) {
        *caisse = 2000.0f;
        return;
    }
    if (fscanf(f, "%f", caisse) != 1 || *caisse < 0.0f) {
        *caisse = 2000.0f;
    }
    fclose(f);
}

// --- Suppressions avec controle strict d'integrite referentielle ---
void supprimerCategorieSecurisee(Categorie **categories, Kart *karts, Course *courses) {
    if (*categories == NULL) {
        printf("Aucune categorie a supprimer.\n");
        return;
    }
    afficherCategories(*categories);
    int id = lireEntier("ID de la categorie a supprimer : ", 1, 1000000);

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
    if (*pilotes == NULL) {
        printf("Aucun pilote a supprimer.\n");
        return;
    }
    afficherPilotes(*pilotes);
    int mat = lireEntier("Matricule du pilote a supprimer : ", 1, 1000000);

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
    if (*karts == NULL) {
        printf("Aucun kart a supprimer.\n");
        return;
    }
    afficherKarts(*karts);
    int id = lireEntier("ID du kart a supprimer : ", 1, 1000000);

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

// --- Logique metier & temps reel ---

// Duree d'une course en minutes : nombre de tours x temps unitaire (CDC 4.3.1).
// Une course issue d'un ancien fichier (sans nb_tours) prend la duree max de la categorie.
static int dureeCourse(Course *c, Categorie *cat) {
    if (c->nb_tours > 0) return c->nb_tours * cat->temps_tour;
    return cat->duree_reservation;
}

// Lance la course 'c' sur le kart 'k' a l'instant 'debut'.
static void demarrerCourse(Course *c, Kart *k, Categorie *cat, time_t debut, float *caisse) {
    c->etat = EN_COURS;
    k->etat = EN_COURSE;
    k->course_en_cours = c->identifiant;
    k->compteur_courses++;
    k->date_disponibilite = debut + (time_t)dureeCourse(c, cat) * 60;
    *caisse += cat->prix_inscription;
}

// Plus ancienne course en attente d'une categorie (la liste est dans l'ordre d'inscription)
static Course* premiereCourseEnAttente(Course *courses, int idCat) {
    Course *c = courses;
    while (c != NULL) {
        if (c->etat == EN_ATTENTE && c->id_categorie == idCat) return c;
        c = c->suivant;
    }
    return NULL;
}

// Met a jour karts ET courses selon l'heure actuelle (CDC 4.3.2, temps reel) :
//  - course terminee -> course 'realisee', pilote +1, kart 'libre' ou 'attente_revision'
//  - revision terminee -> kart 'libre'
//  - kart libre -> la plus ancienne course 'en_attente' de sa categorie demarre
//    automatiquement, a l'heure ou le kart s'est libere (CDC 2.1, scenario Flen/Flena).
// Renvoie le nombre de courses demarrees.
int actualiserSysteme(Categorie *categories, Pilote *pilotes, Kart *karts, Course *courses, float *caisse) {
    time_t maintenant = time(NULL);
    int demarrees = 0;
    Kart *k = karts;

    while (k != NULL) {
        time_t debut = maintenant; // instant ou le kart est devenu disponible
        int continuer = 1;

        while (continuer) {
            continuer = 0;

            if (k->etat == EN_COURSE && difftime(maintenant, k->date_disponibilite) >= 0) {
                Course *c = chercherCourseParId(courses, k->course_en_cours);
                if (c != NULL && c->etat == EN_COURS) {
                    c->etat = REALISEE;
                    Pilote *p = chercherPiloteParMatricule(pilotes, c->matricule_pilote);
                    if (p != NULL) p->nb_courses++;
                }
                k->course_en_cours = -1;
                k->etat = (k->compteur_courses >= k->max_courses) ? ATTENTE_REVISION : LIBRE;
                debut = k->date_disponibilite;
                continuer = 1;
            } else if (k->etat == REVISION && difftime(maintenant, k->date_disponibilite) >= 0) {
                k->etat = LIBRE;
                debut = k->date_disponibilite;
                continuer = 1;
            } else if (k->etat == LIBRE && k->compteur_courses < k->max_courses) {
                Course *c = premiereCourseEnAttente(courses, k->id_categorie);
                Categorie *cat = chercherCategorieParId(categories, k->id_categorie);
                if (c != NULL && cat != NULL) {
                    demarrerCourse(c, k, cat, debut, caisse);
                    demarrees++;
                    continuer = 1; // la course a pu deja se terminer entre-temps
                }
            }
        }
        k = k->suivant;
    }
    return demarrees;
}

void validerInscription(Course **courses, Pilote *pilotes, Categorie *categories, Kart *karts, float *caisse) {
    if (pilotes == NULL || categories == NULL) {
        printf("Erreur : il faut au moins un pilote et une categorie.\n");
        return;
    }

    afficherPilotes(pilotes);
    int mat = lireEntier("Matricule du pilote : ", 1, 1000000);
    Pilote *p = chercherPiloteParMatricule(pilotes, mat);
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }

    // Interdire la double inscription simultanee du meme pilote
    Course *verif = *courses;
    while (verif != NULL) {
        if (verif->matricule_pilote == mat && (verif->etat == EN_COURS || verif->etat == EN_ATTENTE)) {
            printf("Erreur : ce pilote a deja une course active ou en attente (#%d).\n", verif->identifiant);
            return;
        }
        verif = verif->suivant;
    }

    afficherCategories(categories);
    int idCat = lireEntier("ID de la categorie demandee : ", 1, 1000000);
    Categorie *cat = chercherCategorieParId(categories, idCat);
    if (cat == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }

    if (p->niveau != cat->niveau) {
        printf("Avertissement : niveau du pilote (%s) different de la categorie (%s).\n",
               niveauVersTexte(p->niveau), niveauVersTexte(cat->niveau));
    }

    Kart *k = chercherKartParCategorie(karts, idCat);
    if (k == NULL) {
        printf("Erreur : aucun kart n'est affecte a cette categorie.\n");
        return;
    }

    // Duree = nombre de tours x temps unitaire, sans depasser la duree max de la categorie
    int maxTours = cat->duree_reservation / cat->temps_tour;
    if (maxTours < 1) maxTours = 1;
    char message[120];
    snprintf(message, sizeof(message), "Nombre de tours (1 a %d, %d min par tour, %d min max) : ",
             maxTours, cat->temps_tour, cat->duree_reservation);
    int nbTours = lireEntier(message, 1, maxTours);
    int duree = nbTours * cat->temps_tour;

    if (k->etat == ATTENTE_REVISION || k->etat == REVISION ||
        (k->etat == LIBRE && k->compteur_courses >= k->max_courses)) {
        printf("Kart #%d indisponible (%s : %d/%d courses). Revision requise !\n",
               k->identifiant, etatKartVersTexte(k->etat), k->compteur_courses, k->max_courses);
        if (k->etat == REVISION) {
            printf("Revision en cours : kart libre dans %d minute(s).\n", minutesRestantes(k->date_disponibilite));
        }
        Course *c = creerCourse(courses, mat, idCat, nbTours, EN_ATTENTE);
        if (c != NULL) printf("Inscription #%d enregistree 'en_attente' (%d tours, %d min). "
                              "Elle demarrera automatiquement apres la revision.\n",
                              c->identifiant, nbTours, duree);
        return;
    }

    if (k->etat == EN_COURSE) {
        printf("Kart #%d occupe ! Temps restant estime : %d minute(s).\n",
               k->identifiant, minutesRestantes(k->date_disponibilite));
        Course *c = creerCourse(courses, mat, idCat, nbTours, EN_ATTENTE);
        if (c != NULL) printf("Inscription #%d placee 'en_attente' (%d tours, %d min). "
                              "Elle demarrera automatiquement a la fin de la course en cours.\n",
                              c->identifiant, nbTours, duree);
        return;
    }

    // Kart libre : la course demarre tout de suite
    Course *c = creerCourse(courses, mat, idCat, nbTours, EN_ATTENTE);
    if (c == NULL) return;
    demarrerCourse(c, k, cat, time(NULL), caisse);

    printf("Course #%d LANCEE avec Kart #%d : %d tours x %d min = %d min !\n",
           c->identifiant, k->identifiant, nbTours, cat->temps_tour, duree);
    printf("Encaissement : +%.2f pieces | Nouveau solde caisse : %.2f pieces.\n",
           cat->prix_inscription, *caisse);
}

void lancerCoursesEnAttente(Course *courses, Pilote *pilotes, Categorie *categories, Kart *karts, float *caisse) {
    // Les courses en attente demarrent automatiquement des que leur kart est libre ;
    // cette entree force simplement une mise a jour et affiche la file d'attente.
    int lancees = actualiserSysteme(categories, pilotes, karts, courses, caisse);
    if (lancees > 0) {
        printf("%d course(s) en attente demarree(s). Nouveau solde caisse : %.2f pieces.\n", lancees, *caisse);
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
            } else {
                printf("Kart #%d en attente de revision : reviser le kart.\n", k->identifiant);
            }
        }
        c = c->suivant;
    }
    if (lancees == 0 && enAttente == 0) {
        printf("Aucune course en attente.\n");
    }
}

// Revision (CDC 2.1 / 4.3.3) : seulement pour un kart 'attente_revision'.
// Le kart passe a l'etat 'revision' pendant DUREE_REVISION_MIN minutes, puis
// actualiserSysteme() le remet 'libre' (et lance la course en attente s'il y en a une).
void reviserKart(Kart *karts, float *caisse) {
    if (karts == NULL) {
        printf("Aucun kart disponible.\n");
        return;
    }

    int nb = 0;
    Kart *k = karts;
    while (k != NULL) {
        if (k->etat == ATTENTE_REVISION) {
            if (nb == 0) printf("\n--- KARTS EN ATTENTE DE REVISION ---\n");
            afficherKart(*k);
            nb++;
        }
        k = k->suivant;
    }
    if (nb == 0) {
        printf("Aucun kart n'est en attente de revision.\n");
        return;
    }

    int id = lireEntier("ID du kart a reviser : ", 1, 1000000);
    k = chercherKartParId(karts, id);
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    if (k->etat != ATTENTE_REVISION) {
        printf("Revision refusee : le kart #%d est '%s' (seuls les karts 'attente_revision' sont revises).\n",
               k->identifiant, etatKartVersTexte(k->etat));
        return;
    }
    if (*caisse < k->cout_revision) {
        printf("Fonds insuffisants pour la revision (Cout: %.2f | Caisse: %.2f).\n",
               k->cout_revision, *caisse);
        return;
    }

    *caisse -= k->cout_revision;
    k->compteur_courses = 0;
    k->etat = REVISION;
    k->date_disponibilite = time(NULL) + DUREE_REVISION_MIN * 60;

    printf("Revision du Kart #%d lancee (-%.2f pieces) !\n", k->identifiant, k->cout_revision);
    printf("Compteur remis a 0 | Etat: REVISION pendant %d min, puis LIBRE | Nouveau solde caisse : %.2f pieces.\n",
           DUREE_REVISION_MIN, *caisse);
}

void consulterEtatEcurie(Categorie *categories, Pilote *pilotes, Kart *karts, Course *courses, float caisse) {
    printf("\n================ ETAT GLOBAL DE L'ECURIE ================\n");
    printf("Solde Caisse : %.2f pieces\n", caisse);
    afficherCategories(categories);
    afficherKarts(karts);
    afficherPilotes(pilotes);
    afficherCourses(courses);
}

void afficherStatistiquesEcurie(Pilote *pilotes, Course *courses, float caisse) {
    int totalCourses = 0, realisees = 0, enCours = 0, enAttente = 0;
    Course *c = courses;
    while (c != NULL) {
        totalCourses++;
        if (c->etat == REALISEE) realisees++;
        else if (c->etat == EN_COURS) enCours++;
        else enAttente++;
        c = c->suivant;
    }

    Pilote *meilleur = NULL, *p = pilotes;
    while (p != NULL) {
        if (meilleur == NULL || p->nb_courses > meilleur->nb_courses) {
            meilleur = p;
        }
        p = p->suivant;
    }

    printf("\n================ STATISTIQUES & CLASSEMENT (BONUS) ================\n");
    printf("Solde actuel de la caisse   : %.2f pieces\n", caisse);
    printf("Total inscriptions          : %d (Realisees: %d | En cours: %d | En attente: %d)\n",
           totalCourses, realisees, enCours, enAttente);
    if (meilleur != NULL && meilleur->nb_courses > 0) {
        printf("Pilote #1 (Plus actif)      : %s (Matricule #%d) avec %d course(s)\n",
               meilleur->nom, meilleur->matricule, meilleur->nb_courses);
    } else {
        printf("Pilote #1 (Plus actif)      : Aucune course realisee pour l'instant.\n");
    }
}

// --- Menus ---
// Chaque menu appelle actualiserSysteme() juste apres le choix de l'utilisateur,
// pour que chaque action travaille sur des etats a jour (courses terminees,
// revisions finies, courses en attente demarrees).

void menuCategories(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, float *caisse) {
    int choix;
    do {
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
        choix = lireEntier("Votre choix : ", 0, 5);
        actualiserSysteme(*categories, *pilotes, *karts, *courses, caisse);

        switch (choix) {
            case 1: ajouterCategorie(categories); pauseConsole(); break;
            case 2: afficherCategories(*categories); pauseConsole(); break;
            case 3: afficherUneCategorie(*categories); pauseConsole(); break;
            case 4: modifierCategorie(*categories); pauseConsole(); break;
            case 5: supprimerCategorieSecurisee(categories, *karts, *courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0);
}

void menuKarts(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, float *caisse) {
    int choix;
    do {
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
        choix = lireEntier("Votre choix : ", 0, 6);
        actualiserSysteme(*categories, *pilotes, *karts, *courses, caisse);

        switch (choix) {
            case 1: ajouterKart(karts, *categories, caisse); pauseConsole(); break;
            case 2: afficherKarts(*karts); pauseConsole(); break;
            case 3: afficherUnKart(*karts); pauseConsole(); break;
            case 4: modifierKart(*karts); pauseConsole(); break;
            case 5: reviserKart(*karts, caisse); pauseConsole(); break;
            case 6: supprimerKartSecurise(karts, *courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0);
}

void menuPilotes(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, float *caisse) {
    int choix;
    do {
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
        choix = lireEntier("Votre choix : ", 0, 5);
        actualiserSysteme(*categories, *pilotes, *karts, *courses, caisse);

        switch (choix) {
            case 1: ajouterPilote(pilotes); pauseConsole(); break;
            case 2: afficherPilotes(*pilotes); pauseConsole(); break;
            case 3: afficherUnPilote(*pilotes); pauseConsole(); break;
            case 4: modifierPilote(*pilotes); pauseConsole(); break;
            case 5: supprimerPiloteSecurise(pilotes, *courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0);
}

void menuCourses(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, float *caisse) {
    int choix;
    do {
        nettoyerEcran();
        printf("+--------------------------------------------------+\n");
        printf("|         GESTION DES COURSES & INSCRIPTIONS       |\n");
        printf("+--------------------------------------------------+\n");
        printf("|  1. Valider une inscription (Lancer course)      |\n");
        printf("|  2. Lancer / voir les courses en attente         |\n");
        printf("|  3. Afficher toutes les courses                  |\n");
        printf("|  4. Afficher une course (par ID)                 |\n");
        printf("|  5. Modifier une course                          |\n");
        printf("|  6. Supprimer une course                         |\n");
        printf("|  0. Retour au menu principal                     |\n");
        printf("+--------------------------------------------------+\n");
        choix = lireEntier("Votre choix : ", 0, 6);
        actualiserSysteme(*categories, *pilotes, *karts, *courses, caisse);

        switch (choix) {
            case 1: validerInscription(courses, *pilotes, *categories, *karts, caisse); pauseConsole(); break;
            case 2: lancerCoursesEnAttente(*courses, *pilotes, *categories, *karts, caisse); pauseConsole(); break;
            case 3: afficherCourses(*courses); pauseConsole(); break;
            case 4: afficherUneCourse(*courses); pauseConsole(); break;
            case 5: modifierCourse(*courses, *pilotes); pauseConsole(); break;
            case 6: supprimerCourse(courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0);
}

void menuPrincipal(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, float *caisse) {
    int choix;
    do {
        actualiserSysteme(*categories, *pilotes, *karts, *courses, caisse);
        nettoyerEcran();
        printf("====================================================\n");
        printf("       GESTION ECURIE KARTING  |  V2 DYNAMIQUE      \n");
        printf("       Solde Caisse : %.2f pieces                  \n", *caisse);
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
        choix = lireEntier("Votre choix : ", 0, 6);
        actualiserSysteme(*categories, *pilotes, *karts, *courses, caisse);

        switch (choix) {
            case 1: menuCategories(categories, pilotes, karts, courses, caisse); break;
            case 2: menuKarts(categories, pilotes, karts, courses, caisse); break;
            case 3: menuPilotes(categories, pilotes, karts, courses, caisse); break;
            case 4: menuCourses(categories, pilotes, karts, courses, caisse); break;
            case 5: consulterEtatEcurie(*categories, *pilotes, *karts, *courses, *caisse); pauseConsole(); break;
            case 6: afficherStatistiquesEcurie(*pilotes, *courses, *caisse); pauseConsole(); break;
            case 0: printf("Sauvegarde des donnees et liberation memoire...\n"); break;
        }
    } while (choix != 0);
}

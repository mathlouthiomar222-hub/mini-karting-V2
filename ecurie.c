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
                   c->identifiant, c->etat);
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
    actualiserEtatsKarts(*karts);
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
    if (strcmp(k->etat, "en_course") == 0) {
        printf("Suppression refusee : ce kart est actuellement 'en_course'.\n");
        return;
    }
    Course *c = courses;
    while (c != NULL) {
        if (c->id_categorie == k->id_categorie && strcmp(c->etat, "en_attente") == 0) {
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
void actualiserSysteme(Course *courses, Pilote *pilotes, Kart *karts) {
    time_t maintenant = time(NULL);
    Kart *k = karts;
    while (k != NULL) {
        if (strcmp(k->etat, "en_course") == 0 && difftime(maintenant, k->date_disponibilite) >= 0) {
            Course *c = chercherCourseParId(courses, k->course_en_cours);
            if (c != NULL && strcmp(c->etat, "en_course") == 0) {
                strcpy(c->etat, "realisee");
                Pilote *p = chercherPiloteParMatricule(pilotes, c->matricule_pilote);
                if (p != NULL) p->nb_courses++;
            }
            k->course_en_cours = -1;
            if (k->compteur_courses >= k->max_courses) {
                strcpy(k->etat, "attente_revision");
            } else {
                strcpy(k->etat, "libre");
            }
        }
        k = k->suivant;
    }
}

void validerInscription(Course **courses, Pilote *pilotes, Categorie *categories, Kart *karts, float *caisse) {
    actualiserSysteme(*courses, pilotes, karts);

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

    // --- AJOUT : Interdire la double inscription simultanee du meme pilote ---
    Course *verif = *courses;
    while (verif != NULL) {
        if (verif->matricule_pilote == mat &&
           (strcmp(verif->etat, "en_course") == 0 || strcmp(verif->etat, "en_attente") == 0)) {
            printf("Erreur : ce pilote a deja une course active ou en attente (#%d).\n", verif->identifiant);
            return;
        }
        verif = verif->suivant;
    }
    // -------------------------------------------------------------------------

    afficherCategories(categories);
    int idCat = lireEntier("ID de la categorie demandee : ", 1, 1000000);
    Categorie *cat = chercherCategorieParId(categories, idCat);
    if (cat == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }

    if (strlen(cat->niveau) > 0 && strcmp(p->niveau, cat->niveau) != 0) {
        printf("Avertissement : niveau du pilote (%s) different de la categorie (%s).\n",
               p->niveau, cat->niveau);
    }

    Kart *k = chercherKartParCategorie(karts, idCat);
    if (k == NULL) {
        printf("Erreur : aucun kart n'est affecte a cette categorie.\n");
        return;
    }

    if (strcmp(k->etat, "attente_revision") == 0 || strcmp(k->etat, "revision") == 0) {
        printf("Kart #%d indisponible (%s : %d/%d courses). Revision requise !\n",
               k->identifiant, k->etat, k->compteur_courses, k->max_courses);
        Course *c = creerCourse(courses, mat, idCat, "en_attente");
        if (c != NULL) printf("Inscription #%d enregistree 'en_attente'.\n", c->identifiant);
        return;
    }

    if (strcmp(k->etat, "en_course") == 0) {
        double secRestantes = difftime(k->date_disponibilite, time(NULL));
        int minRestantes = (int)(secRestantes / 60.0) + 1;
        if (minRestantes < 1) minRestantes = 1;

        printf("Kart #%d occupe ! Temps restant estime : %d minute(s).\n", k->identifiant, minRestantes);
        Course *c = creerCourse(courses, mat, idCat, "en_attente");
        if (c != NULL) printf("Inscription #%d placee 'en_attente'.\n", c->identifiant);
        return;
    }

    Course *c = creerCourse(courses, mat, idCat, "en_course");
    if (c == NULL) return;

    strcpy(k->etat, "en_course");
    k->course_en_cours = c->identifiant;
    k->compteur_courses++;
    k->date_disponibilite = time(NULL) + (cat->duree_reservation * 60);
    *caisse += cat->prix_inscription;

    printf("Course #%d LANCEE avec Kart #%d pour %d min !\n",
           c->identifiant, k->identifiant, cat->duree_reservation);
    printf("Encaissement : +%.2f pieces | Nouveau solde caisse : %.2f pieces.\n",
           cat->prix_inscription, *caisse);
}

void lancerCoursesEnAttente(Course *courses, Pilote *pilotes, Categorie *categories, Kart *karts, float *caisse) {
    actualiserSysteme(courses, pilotes, karts);
    int lancees = 0;

    Course *c = courses;
    while (c != NULL) {
        if (strcmp(c->etat, "en_attente") == 0) {
            Kart *k = chercherKartParCategorie(karts, c->id_categorie);
            Categorie *cat = chercherCategorieParId(categories, c->id_categorie);
            if (k != NULL && cat != NULL && strcmp(k->etat, "libre") == 0 && k->compteur_courses < k->max_courses) {
                strcpy(c->etat, "en_course");
                strcpy(k->etat, "en_course");
                k->course_en_cours = c->identifiant;
                k->compteur_courses++;
                k->date_disponibilite = time(NULL) + (cat->duree_reservation * 60);
                *caisse += cat->prix_inscription;
                printf("Course en attente #%d demarree sur Kart #%d (+%.2f pieces) !\n",
                       c->identifiant, k->identifiant, cat->prix_inscription);
                lancees++;
            }
        }
        c = c->suivant;
    }
    if (lancees == 0) {
        printf("Aucune course en attente ne peut etre lancee pour le moment.\n");
    }
}

void reviserKart(Course *courses, Pilote *pilotes, Kart *karts, float *caisse) {
    actualiserSysteme(courses, pilotes, karts);
    if (karts == NULL) {
        printf("Aucun kart disponible.\n");
        return;
    }
    afficherKarts(karts);
    int id = lireEntier("ID du kart a reviser : ", 1, 1000000);

    Kart *k = chercherKartParId(karts, id);
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    if (strcmp(k->etat, "en_course") == 0) {
        printf("Impossible : ce kart est actuellement en course.\n");
        return;
    }
    if (*caisse < k->cout_revision) {
        printf("Fonds insuffisants pour la revision (Cout: %.2f | Caisse: %.2f).\n",
               k->cout_revision, *caisse);
        return;
    }

    *caisse -= k->cout_revision;
    k->compteur_courses = 0;
    strcpy(k->etat, "libre");

    printf("Revision du Kart #%d effectuee (-%.2f pieces) !\n", k->identifiant, k->cout_revision);
    printf("Compteur remis a 0 | Etat: LIBRE | Nouveau solde caisse : %.2f pieces.\n", *caisse);
}

void consulterEtatEcurie(Categorie *categories, Pilote *pilotes, Kart *karts, Course *courses, float caisse) {
    actualiserSysteme(courses, pilotes, karts);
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
        if (strcmp(c->etat, "realisee") == 0) realisees++;
        else if (strcmp(c->etat, "en_course") == 0) enCours++;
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

void menuCategories(Categorie **categories, Kart *karts, Course *courses) {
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

        switch (choix) {
            case 1: ajouterCategorie(categories); pauseConsole(); break;
            case 2: afficherCategories(*categories); pauseConsole(); break;
            case 3: afficherUneCategorie(*categories); pauseConsole(); break;
            case 4: modifierCategorie(*categories); pauseConsole(); break;
            case 5: supprimerCategorieSecurisee(categories, karts, courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0);
}

void menuKarts(Kart **karts, Categorie *categories, Course *courses, Pilote *pilotes, float *caisse) {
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

        switch (choix) {
            case 1: ajouterKart(karts, categories, caisse); pauseConsole(); break;
            case 2: actualiserSysteme(courses, pilotes, *karts); afficherKarts(*karts); pauseConsole(); break;
            case 3: actualiserSysteme(courses, pilotes, *karts); afficherUnKart(*karts); pauseConsole(); break;
            case 4: modifierKart(*karts); pauseConsole(); break;
            case 5: reviserKart(courses, pilotes, *karts, caisse); pauseConsole(); break;
            case 6: supprimerKartSecurise(karts, courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0);
}

void menuPilotes(Pilote **pilotes, Course *courses) {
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

        switch (choix) {
            case 1: ajouterPilote(pilotes); pauseConsole(); break;
            case 2: afficherPilotes(*pilotes); pauseConsole(); break;
            case 3: afficherUnPilote(*pilotes); pauseConsole(); break;
            case 4: modifierPilote(*pilotes); pauseConsole(); break;
            case 5: supprimerPiloteSecurise(pilotes, courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0);
}

void menuCourses(Course **courses, Pilote *pilotes, Categorie *categories, Kart *karts, float *caisse) {
    int choix;
    do {
        nettoyerEcran();
        printf("+--------------------------------------------------+\n");
        printf("|         GESTION DES COURSES & INSCRIPTIONS       |\n");
        printf("+--------------------------------------------------+\n");
        printf("|  1. Valider une inscription (Lancer course)      |\n");
        printf("|  2. Lancer les courses en attente                |\n");
        printf("|  3. Afficher toutes les courses                  |\n");
        printf("|  4. Afficher une course (par ID)                 |\n");
        printf("|  5. Modifier une course                          |\n");
        printf("|  6. Supprimer une course                         |\n");
        printf("|  0. Retour au menu principal                     |\n");
        printf("+--------------------------------------------------+\n");
        choix = lireEntier("Votre choix : ", 0, 6);

        switch (choix) {
            case 1: validerInscription(courses, pilotes, categories, karts, caisse); pauseConsole(); break;
            case 2: lancerCoursesEnAttente(*courses, pilotes, categories, karts, caisse); pauseConsole(); break;
            case 3:
                actualiserSysteme(*courses, pilotes, karts);
                afficherCourses(*courses);
                pauseConsole();
                break;
            case 4: afficherUneCourse(*courses); pauseConsole(); break;
            case 5: modifierCourse(*courses, pilotes); pauseConsole(); break;
            case 6: supprimerCourse(courses); pauseConsole(); break;
            case 0: break;
        }
    } while (choix != 0);
}

void menuPrincipal(Categorie **categories, Pilote **pilotes, Kart **karts, Course **courses, float *caisse) {
    int choix;
    do {
        actualiserSysteme(*courses, *pilotes, *karts);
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

        switch (choix) {
            case 1: menuCategories(categories, *karts, *courses); break;
            case 2: menuKarts(karts, *categories, *courses, *pilotes, caisse); break;
            case 3: menuPilotes(pilotes, *courses); break;
            case 4: menuCourses(courses, *pilotes, *categories, *karts, caisse); break;
            case 5: consulterEtatEcurie(*categories, *pilotes, *karts, *courses, *caisse); pauseConsole(); break;
            case 6: afficherStatistiquesEcurie(*pilotes, *courses, *caisse); pauseConsole(); break;
            case 0: printf("Sauvegarde des donnees et liberation memoire...\n"); break;
        }
    } while (choix != 0);
}

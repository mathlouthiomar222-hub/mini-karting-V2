#include "ecurie.h"

void initialiserEcurie(Ecurie *e) {
    e->nbCategories = 0;
    e->nbKarts = 0;
    e->nbPilotes = 0;
    e->nbCourses = 0;
    e->caisse = CAPITAL_INITIAL;
}

void supprimerCategorieSecurisee(Ecurie *e) {
    int ok = 0;
    if (e->nbCategories <= 0) {
        printf("Aucune categorie a supprimer.\n");
        return;
    }
    afficherCategories(e->categories, e->nbCategories);
    int id = lireEntier("ID de la categorie a supprimer : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexCategorieParId(e->categories, e->nbCategories, id);
    if (idx < 0) {
        printf("Categorie introuvable.\n");
        return;
    }
    if (chercherIndexKartParCategorie(e->karts, e->nbKarts, id) >= 0) {
        printf("Suppression refusee : un kart est encore affecte a cette categorie.\n");
        return;
    }
    for (int i = 0; i < e->nbCourses; i++) {
        if (e->courses[i].id_categorie == id) {
            printf("Suppression refusee : cette categorie est referencee par la course #%d.\n",
                   e->courses[i].identifiant);
            return;
        }
    }
    for (int i = idx; i < e->nbCategories - 1; i++) {
        e->categories[i] = e->categories[i + 1];
    }
    e->nbCategories--;
    printf("Categorie #%d supprimee avec succes.\n", id);
}

void supprimerPiloteSecurise(Ecurie *e) {
    int ok = 0;
    if (e->nbPilotes <= 0) {
        printf("Aucun pilote a supprimer.\n");
        return;
    }
    afficherPilotes(e->pilotes, e->nbPilotes);
    int mat = lireEntier("Matricule du pilote a supprimer : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexPiloteParMatricule(e->pilotes, e->nbPilotes, mat);
    if (idx < 0) {
        printf("Pilote introuvable.\n");
        return;
    }
    for (int i = 0; i < e->nbCourses; i++) {
        if (e->courses[i].matricule_pilote == mat) {
            printf("Suppression refusee : ce pilote est inscrit dans la course #%d (%s).\n",
                   e->courses[i].identifiant, etatCourseVersTexte(e->courses[i].etat));
            return;
        }
    }
    for (int i = idx; i < e->nbPilotes - 1; i++) {
        e->pilotes[i] = e->pilotes[i + 1];
    }
    e->nbPilotes--;
    printf("Pilote #%d supprime avec succes.\n", mat);
}

void supprimerKartSecurise(Ecurie *e) {
    int ok = 0;
    if (e->nbKarts <= 0) {
        printf("Aucun kart a supprimer.\n");
        return;
    }
    afficherKarts(e->karts, e->nbKarts);
    int id = lireEntier("ID du kart a supprimer : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexKartParId(e->karts, e->nbKarts, id);
    if (idx < 0) {
        printf("Kart introuvable.\n");
        return;
    }
    if (e->karts[idx].etat == EN_COURSE) {
        printf("Suppression refusee : ce kart est actuellement 'en_course'.\n");
        return;
    }
    for (int i = 0; i < e->nbCourses; i++) {
        if (e->courses[i].id_categorie == e->karts[idx].id_categorie &&
            e->courses[i].etat == EN_ATTENTE) {
            printf("Suppression refusee : la course #%d est 'en_attente' sur la categorie de ce kart.\n",
                   e->courses[i].identifiant);
            return;
        }
    }
    for (int i = idx; i < e->nbKarts - 1; i++) {
        e->karts[i] = e->karts[i + 1];
    }
    e->nbKarts--;
    printf("Kart #%d supprime avec succes.\n", id);
}

void consulterEtatEcurie(const Ecurie *e) {
    printf("\n================ ETAT GLOBAL DE L'ECURIE ================\n");
    printf("Solde Caisse : %.2f pieces\n", e->caisse);
    afficherCategories(e->categories, e->nbCategories);
    afficherKarts(e->karts, e->nbKarts);
    afficherPilotes(e->pilotes, e->nbPilotes);
    afficherCourses(e->courses, e->nbCourses);
}

static void menuCategories(Ecurie *e) {
    int choix = 0, ok = 0;
    do {
        nettoyerEcran();
        printf("============Gerer les categories============\n");
        printf("Tapez\n");
        printf("1) Ajouter une categorie\n");
        printf("2) Afficher les categories\n");
        printf("3) Afficher une categorie (par ID)\n");
        printf("4) Modifier une categorie\n");
        printf("5) Supprimer une categorie\n");
        printf("6) Retour menu principal\n");
        choix = lireEntier("Votre choix : ", 1, 6, &ok);
        if (!ok || arretDemande()) break;

        switch (choix) {
            case 1: ajouterCategorie(e->categories, &e->nbCategories); pauseConsole(); break;
            case 2: afficherCategories(e->categories, e->nbCategories); pauseConsole(); break;
            case 3: afficherUneCategorie(e->categories, e->nbCategories); pauseConsole(); break;
            case 4: modifierCategorie(e->categories, e->nbCategories); pauseConsole(); break;
            case 5: supprimerCategorieSecurisee(e); pauseConsole(); break;
            case 6: break;
        }
    } while (choix != 6 && !arretDemande());
}

static void menuKarts(Ecurie *e) {
    int choix = 0, ok = 0;
    do {
        nettoyerEcran();
        printf("============Gerer les karts============\n");
        printf("Tapez\n");
        printf("1) Ajouter un kart\n");
        printf("2) Afficher les karts\n");
        printf("3) Afficher un kart (par ID)\n");
        printf("4) Modifier un kart\n");
        printf("5) Supprimer un kart\n");
        printf("6) Retour menu principal\n");
        choix = lireEntier("Votre choix : ", 1, 6, &ok);
        if (!ok || arretDemande()) break;

        switch (choix) {
            case 1: ajouterKart(e->karts, &e->nbKarts, e->categories, e->nbCategories, &e->caisse); pauseConsole(); break;
            case 2: afficherKarts(e->karts, e->nbKarts); pauseConsole(); break;
            case 3: afficherUnKart(e->karts, e->nbKarts); pauseConsole(); break;
            case 4: modifierKart(e->karts, e->nbKarts); pauseConsole(); break;
            case 5: supprimerKartSecurise(e); pauseConsole(); break;
            case 6: break;
        }
    } while (choix != 6 && !arretDemande());
}

static void menuPilotes(Ecurie *e) {
    int choix = 0, ok = 0;
    do {
        nettoyerEcran();
        printf("============Gerer les pilotes============\n");
        printf("Tapez\n");
        printf("1) Ajouter un pilote\n");
        printf("2) Afficher les pilotes\n");
        printf("3) Afficher un pilote (par matricule)\n");
        printf("4) Modifier un pilote\n");
        printf("5) Supprimer un pilote\n");
        printf("6) Retour menu principal\n");
        choix = lireEntier("Votre choix : ", 1, 6, &ok);
        if (!ok || arretDemande()) break;

        switch (choix) {
            case 1: ajouterPilote(e->pilotes, &e->nbPilotes); pauseConsole(); break;
            case 2: afficherPilotes(e->pilotes, e->nbPilotes); pauseConsole(); break;
            case 3: afficherUnPilote(e->pilotes, e->nbPilotes); pauseConsole(); break;
            case 4: modifierPilote(e->pilotes, e->nbPilotes); pauseConsole(); break;
            case 5: supprimerPiloteSecurise(e); pauseConsole(); break;
            case 6: break;
        }
    } while (choix != 6 && !arretDemande());
}

static void menuCourses(Ecurie *e) {
    int choix = 0, ok = 0;
    do {
        nettoyerEcran();
        printf("============Gerer les courses============\n");
        printf("Tapez\n");
        printf("1) Ajouter une course\n");
        printf("2) Afficher les courses\n");
        printf("3) Afficher une course (par ID)\n");
        printf("4) Modifier une course\n");
        printf("5) Supprimer une course\n");
        printf("6) Retour menu principal\n");
        choix = lireEntier("Votre choix : ", 1, 6, &ok);
        if (!ok || arretDemande()) break;

        switch (choix) {
            case 1:
                ajouterCourse(e->courses, &e->nbCourses,
                              e->pilotes, e->nbPilotes,
                              e->categories, e->nbCategories,
                              e->karts, e->nbKarts);
                pauseConsole();
                break;
            case 2: afficherCourses(e->courses, e->nbCourses); pauseConsole(); break;
            case 3: afficherUneCourse(e->courses, e->nbCourses); pauseConsole(); break;
            case 4: modifierCourse(e->courses, e->nbCourses, e->categories, e->nbCategories, e->pilotes, e->nbPilotes); pauseConsole(); break;
            case 5: supprimerCourse(e->courses, &e->nbCourses); pauseConsole(); break;
            case 6: break;
        }
    } while (choix != 6 && !arretDemande());
}

void menuPrincipal(Ecurie *e) {
    int choix = 0, ok = 0;
    do {
        nettoyerEcran();
        printf("============ECURIE (V1 STATIQUE)============\n");
        printf("Solde Caisse : %.2f pieces\n", e->caisse);
        printf("Tapez\n");
        printf("1) Gerer les categories\n");
        printf("2) Gerer les karts\n");
        printf("3) Gerer les pilotes\n");
        printf("4) Gerer les courses\n");
        printf("5) Consulter l'etat de l'ecurie\n");
        printf("6) Quitter\n");
        choix = lireEntier("Votre choix : ", 1, 6, &ok);
        if (!ok || arretDemande()) break;

        switch (choix) {
            case 1: menuCategories(e); break;
            case 2: menuKarts(e); break;
            case 3: menuPilotes(e); break;
            case 4: menuCourses(e); break;
            case 5: consulterEtatEcurie(e); pauseConsole(); break;
            case 6: printf("Fermeture de l'application V1.\n"); break;
        }
    } while (choix != 6 && !arretDemande());
}

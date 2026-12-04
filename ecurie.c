#include "ecurie.h"

void nettoyerEcran() {
    fflush(stdout);
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseConsole() {
    printf("\nAppuyez sur Entree pour continuer...");
    viderBuffer();
    getchar();
}

void terminerCourse(Course *courses, Kart *karts, Categorie *categories, float *caisse) {
    int idCourse;
    printf("ID de la course a terminer : ");
    scanf("%d", &idCourse);

    Course *c = chercherCourseParId(courses, idCourse);
    if (c == NULL) {
        printf("Erreur : course introuvable.\n");
        return;
    }
    if (strcmp(c->statut, "terminee") == 0) {
        printf("Cette course est deja terminee.\n");
        return;
    }

    strcpy(c->statut, "terminee");
    Kart *k = chercherKartParNumero(karts, c->numero_kart);
    if (k != NULL) strcpy(k->etat, "disponible");

    Categorie *cat = chercherCategorieParId(categories, c->id_categorie);
    if (cat != NULL) {
        *caisse += cat->tarif;
        printf("Course #%d terminee. Recette de %.2f DT ajoutee (Caisse : %.2f DT).\n",
               c->identifiant, cat->tarif, *caisse);
    }
}

void reviserKart(Kart *karts, float *caisse) {
    int numKart;
    float coutRevision;
    printf("Numero du kart a envoyer en revision : ");
    scanf("%d", &numKart);

    Kart *k = chercherKartParNumero(karts, numKart);
    if (k == NULL) {
        printf("Erreur : kart introuvable.\n");
        return;
    }

    printf("Cout de la revision (DT) : ");
    scanf("%f", &coutRevision);
    if (*caisse < coutRevision) {
        printf("Fonds insuffisants dans la caisse (Solde : %.2f DT).\n", *caisse);
        return;
    }

    *caisse -= coutRevision;
    strcpy(k->etat, "en_revision");
    printf("Kart #%d place en revision. Nouveau solde caisse : %.2f DT.\n", numKart, *caisse);
}

void menuCategories(Categorie **categories) {
    int choix, id;
    do {
        nettoyerEcran();
        printf("+------------------------------------------+\n");
        printf("|           GESTION DES CATEGORIES         |\n");
        printf("+------------------------------------------+\n");
        printf("|  1. Ajouter une categorie                |\n");
        printf("|  2. Afficher toutes les categories       |\n");
        printf("|  3. Supprimer une categorie              |\n");
        printf("|  0. Retour au menu principal             |\n");
        printf("+------------------------------------------+\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterCategorie(categories); pauseConsole(); break;
            case 2: afficherCategories(*categories); pauseConsole(); break;
            case 3:
                printf("ID de la categorie a supprimer : ");
                scanf("%d", &id);
                supprimerCategorie(categories, id);
                pauseConsole();
                break;
            case 0: break;
            default: printf("Choix invalide.\n"); pauseConsole();
        }
    } while (choix != 0);
}

void menuPilotes(Pilote **pilotes) {
    int choix, mat;
    do {
        nettoyerEcran();
        printf("+------------------------------------------+\n");
        printf("|            GESTION DES PILOTES           |\n");
        printf("+------------------------------------------+\n");
        printf("|  1. Ajouter un pilote                    |\n");
        printf("|  2. Afficher tous les pilotes            |\n");
        printf("|  3. Supprimer un pilote                  |\n");
        printf("|  0. Retour au menu principal             |\n");
        printf("+------------------------------------------+\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterPilote(pilotes); pauseConsole(); break;
            case 2: afficherPilotes(*pilotes); pauseConsole(); break;
            case 3:
                printf("Matricule du pilote a supprimer : ");
                scanf("%d", &mat);
                supprimerPilote(pilotes, mat);
                pauseConsole();
                break;
            case 0: break;
            default: printf("Choix invalide.\n"); pauseConsole();
        }
    } while (choix != 0);
}

void menuKarts(Kart **karts, Categorie *categories, float *caisse) {
    int choix, num;
    do {
        nettoyerEcran();
        printf("+------------------------------------------+\n");
        printf("|             GESTION DES KARTS            |\n");
        printf("+------------------------------------------+\n");
        printf("|  1. Ajouter un kart                      |\n");
        printf("|  2. Afficher tous les karts              |\n");
        printf("|  3. Envoyer un kart en revision          |\n");
        printf("|  4. Supprimer un kart                    |\n");
        printf("|  0. Retour au menu principal             |\n");
        printf("+------------------------------------------+\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterKart(karts, categories); pauseConsole(); break;
            case 2: afficherKarts(*karts); pauseConsole(); break;
            case 3: reviserKart(*karts, caisse); pauseConsole(); break;
            case 4:
                printf("Numero du kart a supprimer : ");
                scanf("%d", &num);
                supprimerKart(karts, num);
                pauseConsole();
                break;
            case 0: break;
            default: printf("Choix invalide.\n"); pauseConsole();
        }
    } while (choix != 0);
}

void menuCourses(Course **courses, Pilote *pilotes, Kart *karts, Categorie *categories, float *caisse) {
    int choix, id;
    do {
        nettoyerEcran();
        printf("+------------------------------------------+\n");
        printf("|            GESTION DES COURSES           |\n");
        printf("+------------------------------------------+\n");
        printf("|  1. Planifier une course                 |\n");
        printf("|  2. Afficher toutes les courses          |\n");
        printf("|  3. Terminer une course (Encaisser)      |\n");
        printf("|  4. Supprimer une course                 |\n");
        printf("|  0. Retour au menu principal             |\n");
        printf("+------------------------------------------+\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: ajouterCourse(courses, pilotes, karts, categories); pauseConsole(); break;
            case 2: afficherCourses(*courses); pauseConsole(); break;
            case 3: terminerCourse(*courses, karts, categories, caisse); pauseConsole(); break;
            case 4:
                printf("ID de la course a supprimer : ");
                scanf("%d", &id);
                supprimerCourse(courses, id);
                pauseConsole();
                break;
            case 0: break;
            default: printf("Choix invalide.\n"); pauseConsole();
        }
    } while (choix != 0);
}

void menuPrincipal(Categorie **categories, Kart **karts, Pilote **pilotes, Course **courses, float *caisse) {
    int choix;
    do {
        nettoyerEcran();
        printf("==================================================\n");
        printf("     GESTION ECURIE KARTING  |  V2 DYNAMIQUE      \n");
        printf("     Solde Caisse : %.2f DT                       \n", *caisse);
        printf("==================================================\n");
        printf("  1. Gestion des Categories\n");
        printf("  2. Gestion des Pilotes\n");
        printf("  3. Gestion des Karts & Revisions\n");
        printf("  4. Gestion des Courses & Encaissements\n");
        printf("--------------------------------------------------\n");
        printf("  0. Sauvegarder et Quitter\n");
        printf("==================================================\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1: menuCategories(categories); break;
            case 2: menuPilotes(pilotes); break;
            case 3: menuKarts(karts, *categories, caisse); break;
            case 4: menuCourses(courses, *pilotes, *karts, *categories, caisse); break;
            case 0: break;
            default: printf("Choix invalide.\n"); pauseConsole();
        }
    } while (choix != 0);
}

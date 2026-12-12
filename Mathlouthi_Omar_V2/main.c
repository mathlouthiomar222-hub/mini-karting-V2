#include "lib.h"
#include "categorie.h"
#include "pilote.h"
#include "Kart.h"
#include "Course.h"
#include "ecurie.h"

int main(void) {
    Categorie *categories = NULL;
    Pilote *pilotes = NULL;
    Kart *karts = NULL;
    Course *courses = NULL;
    StatsFinancieres fin;

    installerGestionSignaux();
    CREER_DOSSIER("data");

    /* 1. Chargement initial unique depuis les fichiers (CDC 4.2) */
    int chargementOk = 1;
    chargementOk &= chargerCategories(&categories);
    chargementOk &= chargerPilotes(&pilotes);
    chargementOk &= chargerKarts(&karts);
    chargementOk &= chargerCourses(&courses);
    chargerCaisse(&fin);

    if (!chargementOk) {
        fprintf(stderr, "Erreur critique lors du chargement des fichiers (memoire insuffisante).\n");
        libererCategories(&categories);
        libererPilotes(&pilotes);
        libererKarts(&karts);
        libererCourses(&courses);
        return 1;
    }

    reconcilierDonneesApresChargement(categories, pilotes, karts, courses);

    /* 2. Execution en memoire dynamique (listes chainees) */
    menuPrincipal(&categories, &pilotes, &karts, &courses, &fin);

    /* 3. Sauvegarde finale unique et atomique dans les fichiers (CDC 4.2) */
    int sauvegardeOk = 1;
    sauvegardeOk &= sauvegarderCategories(categories);
    sauvegardeOk &= sauvegarderPilotes(pilotes);
    sauvegardeOk &= sauvegarderKarts(karts);
    sauvegardeOk &= sauvegarderCourses(courses);
    sauvegardeOk &= sauvegarderCaisse(&fin);

    /* 4. Liberation de la memoire dynamique */
    libererCategories(&categories);
    libererPilotes(&pilotes);
    libererKarts(&karts);
    libererCourses(&courses);

    if (!sauvegardeOk) {
        fprintf(stderr, "Attention : erreur lors de la sauvegarde d'un ou plusieurs fichiers dans data/.\n");
        return 1;
    }

    printf("Toutes les donnees sont sauvegardees dans data/. Au revoir !\n");
    return 0;
}

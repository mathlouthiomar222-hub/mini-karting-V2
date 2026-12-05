#include "lib.h"
#include "categorie.h"
#include "pilote.h"
#include "Kart.h"
#include "Course.h"
#include "ecurie.h"

int main() {
    Categorie *categories = NULL;
    Pilote *pilotes = NULL;
    Kart *karts = NULL;
    Course *courses = NULL;
    float caisse = 2000.0f;

    // Creation automatique du dossier data/ s'il n'existe pas encore
    CREER_DOSSIER("data");

    // 1. Chargement initial unique depuis les fichiers
    chargerCategories(&categories);
    chargerPilotes(&pilotes);
    chargerKarts(&karts);
    chargerCourses(&courses);
    chargerCaisse(&caisse);

    // 2. Execution en memoire dynamique (listes chainees)
    menuPrincipal(&categories, &pilotes, &karts, &courses, &caisse);

    // 3. Sauvegarde finale unique dans les fichiers
    sauvegarderCategories(categories);
    sauvegarderPilotes(pilotes);
    sauvegarderKarts(karts);
    sauvegarderCourses(courses);
    sauvegarderCaisse(caisse);

    // 4. Liberation de la memoire dynamique
    libererCategories(&categories);
    libererPilotes(&pilotes);
    libererKarts(&karts);
    libererCourses(&courses);

    printf("Toutes les donnees sont sauvegardees dans data/. Au revoir !\n");
    return 0;
}

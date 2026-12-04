#include "lib.h"
#include "categorie.h"
#include "kart.h"
#include "pilote.h"
#include "course.h"
#include "ecurie.h"

int main() {
    // 1. Initialisation des listes chaînées à NULL (aucune limite MAX)
    Categorie *listeCategories = NULL;
    Kart *listeKarts = NULL;
    Pilote *listePilotes = NULL;
    Course *listeCourses = NULL;
    float caisse = 1000.0; // Exemple de solde initial

    // 2. Chargement automatique des données depuis le dossier data/ au démarrage
    chargerCategories(&listeCategories);
    chargerKarts(&listeKarts);
    chargerPilotes(&listePilotes);
    chargerCourses(&listeCourses);

    // 3. Lancement du menu principal (dans ecurie.c)
    menuPrincipal(&listeCategories, &listeKarts, &listePilotes, &listeCourses, &caisse);

    // 4. Sauvegarde dans les fichiers avant de quitter
    sauvegarderCategories(listeCategories);
    sauvegarderKarts(listeKarts);
    sauvegarderPilotes(listePilotes);
    sauvegarderCourses(listeCourses);

    // 5. Libération propre de toute la mémoire allouée (0 fuite mémoire)
    libererCategories(&listeCategories);
    libererKarts(&listeKarts);
    libererPilotes(&listePilotes);
    libererCourses(&listeCourses);

    printf("Donnees sauvegardees et memoire liberee. Au revoir !\n");
    return 0;
}

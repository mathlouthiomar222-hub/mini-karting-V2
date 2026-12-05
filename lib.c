#include "lib.h"

void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pauseConsole() {
    printf("\nAppuyez sur Entree pour continuer...");
    getchar();
}

int lireEntier(const char *message, int min, int max) {
    int val;
    int ok;
    do {
        printf("%s", message);
        ok = scanf("%d", &val);
        viderBuffer();
        if (ok != 1 || val < min || val > max) {
            printf("Erreur : entrez un entier valide entre %d et %d.\n", min, max);
            ok = 0;
        }
    } while (!ok);
    return val;
}

float lireFlottant(const char *message, float min, float max) {
    float val;
    int ok;
    do {
        printf("%s", message);
        ok = scanf("%f", &val);
        viderBuffer();
        if (ok != 1 || val < min || val > max) {
            printf("Erreur : entrez un nombre valide entre %.2f et %.2f.\n", min, max);
            ok = 0;
        }
    } while (!ok);
    return val;
}

void lireChaine(const char *message, char *dest, int taille) {
    do {
        printf("%s", message);
        if (fgets(dest, taille, stdin) == NULL) {
            dest[0] = '\0';
        } else {
            dest[strcspn(dest, "\n")] = '\0';
        }
        if (strlen(dest) == 0) {
            printf("Erreur : ce champ ne peut pas etre vide.\n");
        }
    } while (strlen(dest) == 0);
}

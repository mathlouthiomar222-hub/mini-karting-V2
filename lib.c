#include "lib.h"

void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pauseConsole() {
    printf("\nAppuyez sur Entree pour continuer...");
    getchar();
}

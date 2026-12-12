#include "ecurie.h"

int main(void) {
    Ecurie ecurie;

    installerGestionSignaux();
    initialiserEcurie(&ecurie);
    menuPrincipal(&ecurie);

    return 0;
}

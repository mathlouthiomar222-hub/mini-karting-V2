#include "lib.h"

void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

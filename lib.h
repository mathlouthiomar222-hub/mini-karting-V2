#ifndef LIB_H
#define LIB_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
    #include <direct.h>
    #define CREER_DOSSIER(d) _mkdir(d)
#else
    #include <sys/stat.h>
    #define CREER_DOSSIER(d) mkdir(d, 0777)
#endif

#define FICHIER_CATEGORIES "data/categories.txt"
#define FICHIER_PILOTES    "data/pilotes.txt"
#define FICHIER_KARTS      "data/karts.txt"
#define FICHIER_COURSES    "data/inscriptions.txt"
#define FICHIER_CAISSE     "data/caisse.txt"

void viderBuffer();
void pauseConsole();
int lireEntier(const char *message, int min, int max);
float lireFlottant(const char *message, float min, float max);
void lireChaine(const char *message, char *dest, int taille);

#endif

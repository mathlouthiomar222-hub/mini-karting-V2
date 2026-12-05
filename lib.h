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

// Premiere ligne de chaque fichier : prochain identifiant a attribuer.
// Ainsi un identifiant n'est jamais reutilise, meme apres suppression + redemarrage.
#define ENTETE_COMPTEUR    "#next="

// Duree d'une revision mecanique (CDC 2.1 / 4.3.3), en minutes
#define DUREE_REVISION_MIN 1

#define TAILLE_LIGNE 256

// --- Enumerations du diagramme de classes ---
typedef enum { LIBRE, EN_COURSE, ATTENTE_REVISION, REVISION } EtatKart;
typedef enum { EN_ATTENTE, EN_COURS, REALISEE } EtatCourse;
typedef enum { DEBUTANT, INTERMEDIAIRE, EXPERT } Niveau;

// Conversions enum <-> texte (utilisees pour l'affichage et les fichiers)
const char* etatKartVersTexte(EtatKart e);
EtatKart texteVersEtatKart(const char *s);
const char* etatCourseVersTexte(EtatCourse e);
EtatCourse texteVersEtatCourse(const char *s);
const char* niveauVersTexte(Niveau n);
Niveau texteVersNiveau(const char *s);
Niveau saisirNiveau(const char *message);

// Saisies securisees
void viderBuffer();
void pauseConsole();
int finEntreeAtteinte();
int lireEntier(const char *message, int min, int max);
float lireFlottant(const char *message, float min, float max);
void lireChaine(const char *message, char *dest, int taille);

// Compteur d'identifiants persistant (premiere ligne "#next=N" des fichiers)
int lireLigneCompteur(const char *ligne, int *prochainId);
void ecrireLigneCompteur(FILE *f, int prochainId);

#endif

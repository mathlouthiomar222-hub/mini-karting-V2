#ifndef LIB_H
#define LIB_H

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <signal.h>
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

#define ENTETE_COMPTEUR    "#next="
#define DUREE_REVISION_MIN 1
#define TAILLE_LIGNE       512
#define CAPITAL_INITIAL    2000.0

/* Enumerations du cahier des charges (Section 2.2) */
typedef enum { LIBRE, EN_COURSE, ATTENTE_REVISION, REVISION } EtatKart;
typedef enum { EN_ATTENTE, EN_COURS, REALISEE } EtatCourse;
typedef enum { DEBUTANT, INTERMEDIAIRE, EXPERT } Niveau;

/* Suivi financier pour statistiques (CDC 4.4) */
typedef struct {
    double solde;
    double total_recettes;
    double total_achats_karts;
    double total_revisions;
} StatsFinancieres;

/* Conversions enum <-> texte */
const char* etatKartVersTexte(EtatKart e);
EtatKart texteVersEtatKart(const char *s);
const char* etatCourseVersTexte(EtatCourse e);
EtatCourse texteVersEtatCourse(const char *s);
const char* niveauVersTexte(Niveau n);
Niveau texteVersNiveau(const char *s);
Niveau saisirNiveau(const char *message, int *ok);

/* Controle d'entree, signaux et console securisee (sans system()) */
void installerGestionSignaux(void);
int arretDemande(void);
void nettoyerEcran(void);
void pauseConsole(void);

/* Saisies securisees (fgets + strtol/strtod, rejet NaN/Inf/suffixes/espaces) */
int lireEntier(const char *message, int min, int max, int *ok);
double lireMontant(const char *message, double min, double max, int *ok);
int lireChaine(const char *message, char *dest, size_t taille);
int egalIgnoreCasse(const char *a, const char *b);
void formaterDateCourante(char *dest, size_t taille);

/* Helpers fichiers */
void rognerFinLigne(char *ligne);
int lireLigneCompteur(const char *ligne, int *prochainId);
void ecrireLigneCompteur(FILE *f, int prochainId);
int remplacerFichierAtomique(const char *tempPath, const char *destPath);

#endif

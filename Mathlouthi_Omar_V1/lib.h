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

#define TAILLE_LIGNE 256
#define MAX_CATEGORIES 100
#define MAX_KARTS      100
#define MAX_PILOTES    200
#define MAX_COURSES    500
#define CAPITAL_INITIAL 2000.0

/* Enumerations du cahier des charges (Section 2.2) */
typedef enum { LIBRE, EN_COURSE, ATTENTE_REVISION, REVISION } EtatKart;
typedef enum { EN_ATTENTE, EN_COURS, REALISEE } EtatCourse;
typedef enum { DEBUTANT, INTERMEDIAIRE, EXPERT } Niveau;

/* Conversions enum <-> texte */
const char* etatKartVersTexte(EtatKart e);
const char* etatCourseVersTexte(EtatCourse e);
const char* niveauVersTexte(Niveau n);
Niveau saisirNiveau(const char *message, int *ok);

/* Controle d'entree et console securisee (sans system()) */
void installerGestionSignaux(void);
int arretDemande(void);
void nettoyerEcran(void);
void pauseConsole(void);

/* Saisies securisees (fgets + strtol/strtod, rejet NaN/Inf/suffixes/espaces seuls) */
int lireEntier(const char *message, int min, int max, int *ok);
double lireMontant(const char *message, double min, double max, int *ok);
int lireChaine(const char *message, char *dest, size_t taille);
int egalIgnoreCasse(const char *a, const char *b);
void formaterDateCourante(char *dest, size_t taille);

#endif

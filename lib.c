#include "lib.h"

// Passe a 1 quand l'entree standard est fermee (EOF) : toutes les saisies
// renvoient alors leur valeur minimale (0 = "Quitter" dans les menus), ce qui
// remonte jusqu'a main() et declenche la sauvegarde finale unique (CDC 4.2).
static int finEntree = 0;

// --- Conversions enum <-> texte ---
const char* etatKartVersTexte(EtatKart e) {
    switch (e) {
        case LIBRE:            return "libre";
        case EN_COURSE:        return "en_course";
        case ATTENTE_REVISION: return "attente_revision";
        case REVISION:         return "revision";
    }
    return "libre";
}

EtatKart texteVersEtatKart(const char *s) {
    if (strcmp(s, "en_course") == 0)        return EN_COURSE;
    if (strcmp(s, "attente_revision") == 0) return ATTENTE_REVISION;
    if (strcmp(s, "revision") == 0)         return REVISION;
    return LIBRE;
}

const char* etatCourseVersTexte(EtatCourse e) {
    switch (e) {
        case EN_ATTENTE: return "en_attente";
        case EN_COURS:   return "en_cours";
        case REALISEE:   return "realisee";
    }
    return "en_attente";
}

EtatCourse texteVersEtatCourse(const char *s) {
    // "en_course" : ancien nom (V2 initiale) relu comme "en_cours"
    if (strcmp(s, "en_cours") == 0 || strcmp(s, "en_course") == 0) return EN_COURS;
    if (strcmp(s, "realisee") == 0) return REALISEE;
    return EN_ATTENTE;
}

const char* niveauVersTexte(Niveau n) {
    switch (n) {
        case DEBUTANT:      return "Debutant";
        case INTERMEDIAIRE: return "Intermediaire";
        case EXPERT:        return "Expert";
    }
    return "Debutant";
}

Niveau texteVersNiveau(const char *s) {
    if (strcmp(s, "Intermediaire") == 0) return INTERMEDIAIRE;
    if (strcmp(s, "Expert") == 0)        return EXPERT;
    return DEBUTANT;
}

Niveau saisirNiveau(const char *message) {
    int choix = lireEntier(message, 1, 3);
    if (choix == 2) return INTERMEDIAIRE;
    if (choix == 3) return EXPERT;
    return DEBUTANT;
}

// --- Saisies securisees ---
void viderBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pauseConsole() {
    if (finEntree) return;
    printf("\nAppuyez sur Entree pour continuer...");
    if (getchar() == EOF) finEntree = 1;
}

int finEntreeAtteinte() {
    return finEntree;
}

static void signalerFinEntree() {
    if (!finEntree) {
        finEntree = 1;
        printf("\nFin de l'entree detectee : sauvegarde et fermeture.\n");
    }
}

int lireEntier(const char *message, int min, int max) {
    int val;
    int ok;
    if (finEntree) return min;
    do {
        printf("%s", message);
        ok = scanf("%d", &val);
        if (ok == EOF) {
            signalerFinEntree();
            return min;
        }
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
    if (finEntree) return min;
    do {
        printf("%s", message);
        ok = scanf("%f", &val);
        if (ok == EOF) {
            signalerFinEntree();
            return min;
        }
        viderBuffer();
        if (ok != 1 || val < min || val > max) {
            printf("Erreur : entrez un nombre valide entre %.2f et %.2f.\n", min, max);
            ok = 0;
        }
    } while (!ok);
    return val;
}

void lireChaine(const char *message, char *dest, int taille) {
    if (finEntree) {
        strncpy(dest, "inconnu", taille - 1);
        dest[taille - 1] = '\0';
        return;
    }
    do {
        printf("%s", message);
        if (fgets(dest, taille, stdin) == NULL) {
            signalerFinEntree();
            strncpy(dest, "inconnu", taille - 1);
            dest[taille - 1] = '\0';
            return;
        }
        // Si '\n' n'est pas dans dest, la saisie depassait 'taille' -> on vide le reste du buffer
        if (strchr(dest, '\n') == NULL) {
            viderBuffer();
        } else {
            dest[strcspn(dest, "\n")] = '\0';
        }

        if (strlen(dest) == 0) {
            printf("Erreur : ce champ ne peut pas etre vide.\n");
        } else if (strchr(dest, ';') != NULL) {
            printf("Erreur : le caractere ';' est interdit.\n");
            dest[0] = '\0'; // Force la boucle do...while a redemander la saisie
        }
    } while (strlen(dest) == 0);
}

// --- Compteur d'identifiants persistant ---
// Renvoie 1 si la ligne est la ligne "#next=N" (et met a jour *prochainId), 0 sinon.
int lireLigneCompteur(const char *ligne, int *prochainId) {
    int n;
    size_t lg = strlen(ENTETE_COMPTEUR);
    if (strncmp(ligne, ENTETE_COMPTEUR, lg) != 0) return 0;
    if (sscanf(ligne + lg, "%d", &n) == 1 && n > *prochainId) {
        *prochainId = n;
    }
    return 1;
}

void ecrireLigneCompteur(FILE *f, int prochainId) {
    fprintf(f, "%s%d\n", ENTETE_COMPTEUR, prochainId);
}

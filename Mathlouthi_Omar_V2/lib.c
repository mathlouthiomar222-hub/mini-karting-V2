#include "lib.h"

#ifdef _WIN32
    #define WIN32_LEAN_AND_MEAN
    #include <windows.h>
#endif

static volatile sig_atomic_t interruptionSignal = 0;
static int finEntree = 0;

static void gererSignal(int sig) {
    (void)sig;
    interruptionSignal = 1;
}

void installerGestionSignaux(void) {
    signal(SIGINT, gererSignal);
#ifdef SIGTERM
    signal(SIGTERM, gererSignal);
#endif
}

int arretDemande(void) {
    return finEntree || interruptionSignal;
}

void nettoyerEcran(void) {
    fflush(stdout);
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (h != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(h, &csbi)) {
        DWORD cellCount = (DWORD)csbi.dwSize.X * (DWORD)csbi.dwSize.Y;
        DWORD count = 0;
        COORD home = {0, 0};
        FillConsoleOutputCharacterA(h, ' ', cellCount, home, &count);
        FillConsoleOutputAttribute(h, csbi.wAttributes, cellCount, home, &count);
        SetConsoleCursorPosition(h, home);
        return;
    }
#endif
    printf("\033[2J\033[H");
    fflush(stdout);
}

void pauseConsole(void) {
    int c;
    if (arretDemande()) return;
    printf("\nAppuyez sur Entree pour continuer...");
    fflush(stdout);
    c = getchar();
    if (c == EOF) {
        finEntree = 1;
        return;
    }
    while (c != '\n' && c != EOF) {
        c = getchar();
        if (c == EOF) {
            finEntree = 1;
            break;
        }
    }
}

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

Niveau saisirNiveau(const char *message, int *ok) {
    int choix = lireEntier(message, 1, 3, ok);
    if (!*ok) return DEBUTANT;
    if (choix == 2) return INTERMEDIAIRE;
    if (choix == 3) return EXPERT;
    return DEBUTANT;
}

static void viderResteLigne(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
    if (c == EOF) finEntree = 1;
}

static int lireLigneBrute(const char *message, char *buf, size_t taille) {
    if (arretDemande()) return 0;
    printf("%s", message);
    fflush(stdout);
    if (fgets(buf, (int)taille, stdin) == NULL) {
        finEntree = 1;
        return 0;
    }
    if (strchr(buf, '\n') == NULL) {
        viderResteLigne();
    } else {
        buf[strcspn(buf, "\r\n")] = '\0';
    }
    return 1;
}

static void rognerEspaces(char *s) {
    size_t len = strlen(s);
    size_t debut = 0;
    while (debut < len && isspace((unsigned char)s[debut])) {
        debut++;
    }
    while (len > debut && isspace((unsigned char)s[len - 1])) {
        len--;
    }
    if (debut > 0) {
        memmove(s, s + debut, len - debut);
    }
    s[len - debut] = '\0';
}

int lireEntier(const char *message, int min, int max, int *ok) {
    char buf[TAILLE_LIGNE];
    *ok = 0;
    while (!arretDemande()) {
        if (!lireLigneBrute(message, buf, sizeof(buf))) {
            return min;
        }
        rognerEspaces(buf);
        if (buf[0] == '\0') {
            printf("Erreur : veuillez entrer un entier entre %d et %d.\n", min, max);
            continue;
        }
        errno = 0;
        char *fin = NULL;
        long val = strtol(buf, &fin, 10);
        if (errno == ERANGE || fin == buf || *fin != '\0' || val < (long)min || val > (long)max) {
            printf("Erreur : entrez un entier valide entre %d et %d.\n", min, max);
            continue;
        }
        *ok = 1;
        return (int)val;
    }
    return min;
}

double lireMontant(const char *message, double min, double max, int *ok) {
    char buf[TAILLE_LIGNE];
    *ok = 0;
    while (!arretDemande()) {
        if (!lireLigneBrute(message, buf, sizeof(buf))) {
            return min;
        }
        rognerEspaces(buf);
        if (buf[0] == '\0') {
            printf("Erreur : veuillez entrer un nombre entre %.2f et %.2f.\n", min, max);
            continue;
        }
        errno = 0;
        char *fin = NULL;
        double val = strtod(buf, &fin);
        if (errno == ERANGE || fin == buf || *fin != '\0' || !isfinite(val) || !(val >= min && val <= max)) {
            printf("Erreur : entrez un nombre valide entre %.2f et %.2f.\n", min, max);
            continue;
        }
        *ok = 1;
        return val;
    }
    return min;
}

int lireChaine(const char *message, char *dest, size_t taille) {
    char buf[TAILLE_LIGNE];
    if (taille == 0) return 0;
    while (!arretDemande()) {
        if (!lireLigneBrute(message, buf, sizeof(buf))) {
            dest[0] = '\0';
            return 0;
        }
        rognerEspaces(buf);
        if (buf[0] == '\0') {
            printf("Erreur : ce champ ne peut pas etre vide.\n");
            continue;
        }
        if (strchr(buf, ';') != NULL) {
            printf("Erreur : le caractere ';' est interdit.\n");
            continue;
        }
        int controleInvalide = 0;
        for (size_t i = 0; buf[i] != '\0'; i++) {
            if ((unsigned char)buf[i] < 32) {
                controleInvalide = 1;
                break;
            }
        }
        if (controleInvalide) {
            printf("Erreur : caracteres de controle interdits.\n");
            continue;
        }
        if (strlen(buf) >= taille) {
            printf("Erreur : saisie trop longue (max %zu caracteres).\n", taille - 1);
            continue;
        }
        strcpy(dest, buf);
        return 1;
    }
    dest[0] = '\0';
    return 0;
}

int egalIgnoreCasse(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) {
            return 0;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

void formaterDateCourante(char *dest, size_t taille) {
    time_t maintenant = time(NULL);
    struct tm *t = localtime(&maintenant);
    if (t == NULL) {
        snprintf(dest, taille, "00/00/0000 00:00");
        return;
    }
    if (strftime(dest, taille, "%d/%m/%Y %H:%M", t) == 0) {
        snprintf(dest, taille, "00/00/0000 00:00");
    }
}

void rognerFinLigne(char *ligne) {
    ligne[strcspn(ligne, "\r\n")] = '\0';
}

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

int remplacerFichierAtomique(const char *tempPath, const char *destPath) {
#ifdef _WIN32
    if (MoveFileExA(tempPath, destPath, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0) {
        return 1;
    }
    remove(destPath);
    if (rename(tempPath, destPath) == 0) {
        return 1;
    }
    remove(tempPath);
    return 0;
#else
    if (rename(tempPath, destPath) == 0) {
        return 1;
    }
    remove(tempPath);
    return 0;
#endif
}

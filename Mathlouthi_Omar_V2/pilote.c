#include "pilote.h"

static int nextMatriculePilote = 1;

#define MESSAGE_NIVEAU_PILOTE "Niveau du pilote (1. Debutant | 2. Intermediaire | 3. Expert) : "

int saisirPilote(int matricule, Pilote *out) {
    Pilote p;
    int ok = 0;

    p.matricule = matricule;
    if (!lireChaine("Nom complet du pilote : ", p.nom, sizeof(p.nom))) return 0;

    p.niveau = saisirNiveau(MESSAGE_NIVEAU_PILOTE, &ok);
    if (!ok) return 0;

    p.nb_courses = 0;
    p.suivant = NULL;
    *out = p;
    return 1;
}

void afficherPilote(const Pilote *p) {
    printf("Pilote #%d | Nom: %s | Niveau: %s | Courses realisees: %d\n",
           p->matricule, p->nom, niveauVersTexte(p->niveau), p->nb_courses);
}

int modifierUnPilote(Pilote *p) {
    Pilote copie;
    int ok = 0;
    if (p == NULL) return 0;
    copie = *p;

    if (!lireChaine("Nouveau nom du pilote : ", copie.nom, sizeof(copie.nom))) return 0;

    copie.niveau = saisirNiveau(MESSAGE_NIVEAU_PILOTE, &ok);
    if (!ok) return 0;

    *p = copie;
    return 1;
}

Pilote* chercherPiloteParMatricule(Pilote *tete, int matricule) {
    Pilote *p = tete;
    while (p != NULL) {
        if (p->matricule == matricule) return p;
        p = p->suivant;
    }
    return NULL;
}

int nomPiloteExiste(const Pilote *tete, const char *nom, int exclureMatricule) {
    const Pilote *p = tete;
    while (p != NULL) {
        if (p->matricule != exclureMatricule && egalIgnoreCasse(p->nom, nom)) {
            return 1;
        }
        p = p->suivant;
    }
    return 0;
}

void ajouterPilote(Pilote **tete) {
    Pilote temp;
    if (!saisirPilote(nextMatriculePilote, &temp)) return;

    if (nomPiloteExiste(*tete, temp.nom, -1)) {
        printf("Erreur : un pilote nomme '%s' existe deja.\n", temp.nom);
        return;
    }

    Pilote *nouveau = (Pilote*)malloc(sizeof(Pilote));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return;
    }
    *nouveau = temp;
    nouveau->suivant = NULL;
    nextMatriculePilote++;

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Pilote *p = *tete;
        while (p->suivant != NULL) p = p->suivant;
        p->suivant = nouveau;
    }
    printf("Pilote #%d (%s) ajoute avec succes.\n", nouveau->matricule, nouveau->nom);
}

void afficherPilotes(const Pilote *tete) {
    if (tete == NULL) {
        printf("Aucun pilote enregistre.\n");
        return;
    }
    printf("\n--- LISTE DES PILOTES ---\n");
    const Pilote *p = tete;
    while (p != NULL) {
        afficherPilote(p);
        p = p->suivant;
    }
}

void afficherUnPilote(const Pilote *tete) {
    int ok = 0;
    if (tete == NULL) {
        printf("Aucun pilote enregistre.\n");
        return;
    }
    int mat = lireEntier("Matricule du pilote : ", 1, INT_MAX, &ok);
    if (!ok) return;

    const Pilote *p = tete;
    while (p != NULL && p->matricule != mat) p = p->suivant;
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }
    afficherPilote(p);
}

void modifierPilote(Pilote *tete, int (*peutModifierNiveau)(void *ctx, int matPilote), void *ctx) {
    int ok = 0;
    if (tete == NULL) {
        printf("Aucun pilote a modifier.\n");
        return;
    }
    afficherPilotes(tete);
    int mat = lireEntier("Matricule du pilote a modifier : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Pilote *p = chercherPiloteParMatricule(tete, mat);
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }
    Pilote sauvegarde = *p;
    if (!modifierUnPilote(p)) return;

    if (p->niveau < sauvegarde.niveau && peutModifierNiveau != NULL && !peutModifierNiveau(ctx, mat)) {
        printf("Modification refusee : impossible de baisser le niveau pendant une course active/en attente.\n");
        *p = sauvegarde;
        return;
    }
    if (nomPiloteExiste(tete, p->nom, p->matricule)) {
        printf("Erreur : un autre pilote porte deja le nom '%s'. Modification annulee.\n", p->nom);
        *p = sauvegarde;
        return;
    }
    printf("Pilote #%d modifie avec succes.\n", p->matricule);
}

int sauvegarderPilotes(const Pilote *tete) {
    const char *tmpPath = FICHIER_PILOTES ".tmp";
    FILE *f = fopen(tmpPath, "w");
    if (f == NULL) return 0;

    ecrireLigneCompteur(f, nextMatriculePilote);
    const Pilote *p = tete;
    while (p != NULL) {
        fprintf(f, "%d;%s;%s;%d\n",
                p->matricule, p->nom, niveauVersTexte(p->niveau), p->nb_courses);
        p = p->suivant;
    }
    int erreur = ferror(f);
    if (fclose(f) != 0 || erreur) {
        remove(tmpPath);
        return 0;
    }
    return remplacerFichierAtomique(tmpPath, FICHIER_PILOTES);
}

int chargerPilotes(Pilote **tete) {
    FILE *f = fopen(FICHIER_PILOTES, "r");
    if (f == NULL) return 1;

    char ligne[TAILLE_LIGNE];
    char niveau[30];
    Pilote temp;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        rognerFinLigne(ligne);
        if (ligne[0] == '\0') continue;
        if (lireLigneCompteur(ligne, &nextMatriculePilote)) continue;

        if (sscanf(ligne, "%d;%59[^;];%29[^;];%d",
                   &temp.matricule, temp.nom, niveau, &temp.nb_courses) != 4) continue;

        if (temp.matricule < 1 || temp.nb_courses < 0) continue;
        if (chercherPiloteParMatricule(*tete, temp.matricule) != NULL) continue;

        temp.niveau = texteVersNiveau(niveau);

        if (temp.matricule >= nextMatriculePilote) {
            nextMatriculePilote = temp.matricule + 1;
        }
        Pilote *nouveau = (Pilote*)malloc(sizeof(Pilote));
        if (nouveau == NULL) {
            fclose(f);
            return 0;
        }
        *nouveau = temp;
        nouveau->suivant = NULL;

        if (*tete == NULL) *tete = nouveau;
        else {
            Pilote *p = *tete;
            while (p->suivant != NULL) p = p->suivant;
            p->suivant = nouveau;
        }
    }
    fclose(f);
    return 1;
}

void libererPilotes(Pilote **tete) {
    Pilote *p = *tete;
    while (p != NULL) {
        Pilote *suiv = p->suivant;
        free(p);
        p = suiv;
    }
    *tete = NULL;
}

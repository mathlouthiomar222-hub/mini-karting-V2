#include "pilote.h"

static int nextMatriculePilote = 1;

#define MSG_NIVEAU_PILOTE "Niveau du pilote (1. Debutant | 2. Intermediaire | 3. Expert) : "

int creerPilote(int matricule, Pilote *out) {
    Pilote p;
    int ok = 0;

    p.matricule = matricule;
    if (!lireChaine("Nom complet du pilote : ", p.nom, sizeof(p.nom))) return 0;

    p.niveau = saisirNiveau(MSG_NIVEAU_PILOTE, &ok);
    if (!ok) return 0;

    p.nb_courses = 0;
    *out = p;
    return 1;
}

void afficherPilote(const Pilote *p) {
    printf("Pilote #%d | Nom: %s | Niveau: %s | Courses realisees: %d\n",
           p->matricule, p->nom, niveauVersTexte(p->niveau), p->nb_courses);
}

int modifierUnPilote(Pilote *p) {
    Pilote copie = *p;
    int ok = 0;

    if (!lireChaine("Nouveau nom du pilote : ", copie.nom, sizeof(copie.nom))) return 0;

    copie.niveau = saisirNiveau(MSG_NIVEAU_PILOTE, &ok);
    if (!ok) return 0;

    *p = copie;
    return 1;
}

void afficherPilotes(const Pilote tab[], int nb) {
    if (nb <= 0) {
        printf("Aucun pilote enregistre.\n");
        return;
    }
    printf("\n--- LISTE DES PILOTES ---\n");
    for (int i = 0; i < nb; i++) {
        afficherPilote(&tab[i]);
    }
}

int chercherIndexPiloteParMatricule(const Pilote tab[], int nb, int matricule) {
    for (int i = 0; i < nb; i++) {
        if (tab[i].matricule == matricule) return i;
    }
    return -1;
}

int nomPiloteExiste(const Pilote tab[], int nb, const char *nom, int exclureMatricule) {
    for (int i = 0; i < nb; i++) {
        if (tab[i].matricule != exclureMatricule && egalIgnoreCasse(tab[i].nom, nom)) {
            return 1;
        }
    }
    return 0;
}

void ajouterPilote(Pilote tab[], int *nb) {
    Pilote p;
    if (*nb >= MAX_PILOTES) {
        printf("Erreur : capacite maximale (%d pilotes) atteinte.\n", MAX_PILOTES);
        return;
    }
    if (!creerPilote(nextMatriculePilote, &p)) return;

    if (nomPiloteExiste(tab, *nb, p.nom, -1)) {
        printf("Erreur : un pilote nomme '%s' existe deja.\n", p.nom);
        return;
    }

    nextMatriculePilote++;
    tab[*nb] = p;
    (*nb)++;
    printf("Pilote #%d (%s) ajoute avec succes.\n", p.matricule, p.nom);
}

void afficherUnPilote(const Pilote tab[], int nb) {
    int ok = 0;
    if (nb <= 0) {
        printf("Aucun pilote enregistre.\n");
        return;
    }
    int mat = lireEntier("Matricule du pilote : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexPiloteParMatricule(tab, nb, mat);
    if (idx < 0) {
        printf("Pilote introuvable.\n");
        return;
    }
    afficherPilote(&tab[idx]);
}

void modifierPilote(Pilote tab[], int nb) {
    int ok = 0;
    if (nb <= 0) {
        printf("Aucun pilote a modifier.\n");
        return;
    }
    afficherPilotes(tab, nb);
    int mat = lireEntier("Matricule du pilote a modifier : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexPiloteParMatricule(tab, nb, mat);
    if (idx < 0) {
        printf("Pilote introuvable.\n");
        return;
    }
    Pilote sauvegarde = tab[idx];
    if (!modifierUnPilote(&tab[idx])) return;

    if (nomPiloteExiste(tab, nb, tab[idx].nom, tab[idx].matricule)) {
        printf("Erreur : un autre pilote porte deja le nom '%s'. Modification annulee.\n", tab[idx].nom);
        tab[idx] = sauvegarde;
        return;
    }
    printf("Pilote #%d modifie avec succes.\n", tab[idx].matricule);
}

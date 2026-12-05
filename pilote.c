#include "pilote.h"

// Prochain matricule : sauvegarde en tete de pilotes.txt, ne recule jamais
static int nextMatriculePilote = 1;

#define MESSAGE_NIVEAU_PILOTE "Niveau du pilote (1. Debutant | 2. Intermediaire | 3. Expert) : "

// --- Fonctions unitaires sur un element ---
Pilote saisirPilote(int matricule) {
    Pilote p;
    p.matricule = matricule;
    lireChaine("Nom complet du pilote : ", p.nom, sizeof(p.nom));
    p.niveau = saisirNiveau(MESSAGE_NIVEAU_PILOTE);
    p.nb_courses = 0;
    p.suivant = NULL;
    return p;
}

void afficherPilote(Pilote p) {
    printf("Pilote #%d | Nom: %s | Niveau: %s | Courses realisees: %d\n",
           p.matricule, p.nom, niveauVersTexte(p.niveau), p.nb_courses);
}

void modifierUnPilote(Pilote *p) {
    if (p == NULL) return;
    lireChaine("Nouveau nom du pilote : ", p->nom, sizeof(p->nom));
    p->niveau = saisirNiveau(MESSAGE_NIVEAU_PILOTE);
}

// --- Fonctions sur la liste chainee ---
Pilote* chercherPiloteParMatricule(Pilote *tete, int matricule) {
    Pilote *p = tete;
    while (p != NULL) {
        if (p->matricule == matricule) return p;
        p = p->suivant;
    }
    return NULL;
}

void ajouterPilote(Pilote **tete) {
    Pilote *nouveau = (Pilote*)malloc(sizeof(Pilote));
    if (nouveau == NULL) return;

    *nouveau = saisirPilote(nextMatriculePilote++);

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Pilote *p = *tete;
        while (p->suivant != NULL) p = p->suivant;
        p->suivant = nouveau;
    }
    printf("Pilote #%d (%s) ajoute avec succes.\n", nouveau->matricule, nouveau->nom);
}

void afficherPilotes(Pilote *tete) {
    if (tete == NULL) {
        printf("Aucun pilote enregistre.\n");
        return;
    }
    printf("\n--- LISTE DES PILOTES ---\n");
    Pilote *p = tete;
    while (p != NULL) {
        afficherPilote(*p);
        p = p->suivant;
    }
}

void afficherUnPilote(Pilote *tete) {
    int mat = lireEntier("Matricule du pilote : ", 1, 1000000);
    Pilote *p = chercherPiloteParMatricule(tete, mat);
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }
    afficherPilote(*p);
}

void modifierPilote(Pilote *tete) {
    if (tete == NULL) {
        printf("Aucun pilote a modifier.\n");
        return;
    }
    afficherPilotes(tete);
    int mat = lireEntier("Matricule du pilote a modifier : ", 1, 1000000);
    Pilote *p = chercherPiloteParMatricule(tete, mat);
    if (p == NULL) {
        printf("Pilote introuvable.\n");
        return;
    }
    modifierUnPilote(p);
    printf("Pilote #%d modifie avec succes.\n", p->matricule);
}

// Format : #next=N puis une ligne par pilote
// matricule;nom;niveau;nb_courses
void sauvegarderPilotes(Pilote *tete) {
    FILE *f = fopen(FICHIER_PILOTES, "w");
    if (f == NULL) return;
    ecrireLigneCompteur(f, nextMatriculePilote);
    Pilote *p = tete;
    while (p != NULL) {
        fprintf(f, "%d;%s;%s;%d\n",
                p->matricule, p->nom, niveauVersTexte(p->niveau), p->nb_courses);
        p = p->suivant;
    }
    fclose(f);
}

void chargerPilotes(Pilote **tete) {
    FILE *f = fopen(FICHIER_PILOTES, "r");
    if (f == NULL) return;

    char ligne[TAILLE_LIGNE];
    char niveau[30];
    Pilote temp;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        if (lireLigneCompteur(ligne, &nextMatriculePilote)) continue;

        if (sscanf(ligne, "%d;%59[^;];%29[^;];%d",
                   &temp.matricule, temp.nom, niveau, &temp.nb_courses) != 4) continue;
        temp.niveau = texteVersNiveau(niveau);

        if (temp.matricule >= nextMatriculePilote) {
            nextMatriculePilote = temp.matricule + 1;
        }
        Pilote *nouveau = (Pilote*)malloc(sizeof(Pilote));
        if (nouveau == NULL) break;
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

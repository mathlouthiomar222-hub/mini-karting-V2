#include "Kart.h"

static int nextIdKart = 1;

int minutesRestantes(time_t fin) {
    double sec = difftime(fin, time(NULL));
    if (sec <= 0.0) return 0;
    return (int)ceil(sec / 60.0);
}

int saisirKart(int id, int idCat, double prixAchat, Kart *out) {
    Kart k;
    int ok = 0;

    k.identifiant = id;
    k.id_categorie = idCat;
    k.prix = prixAchat;

    k.max_courses = lireEntier("Nombre max de courses avant revision (>= 1) : ", 1, 1000, &ok);
    if (!ok) return 0;

    k.cout_revision = lireMontant("Cout d'une revision mecanique (pieces >= 0) : ", 0.0, 100000.0, &ok);
    if (!ok) return 0;

    k.compteur_courses = 0;
    k.etat = LIBRE;
    k.course_en_cours = -1;
    k.date_disponibilite = time(NULL);
    k.date_ajout = k.date_disponibilite;
    k.suivant = NULL;

    *out = k;
    return 1;
}

void afficherKart(const Kart *k) {
    printf("Kart #%d | Cat: #%d | Courses: %d/%d | Prix: %.2f | Rev: %.2f | Etat: %s",
           k->identifiant, k->id_categorie, k->compteur_courses, k->max_courses,
           k->prix, k->cout_revision, etatKartVersTexte(k->etat));
    if (k->etat == EN_COURSE || k->etat == REVISION) {
        printf(" (libre dans %d min)", minutesRestantes(k->date_disponibilite));
    }
    printf("\n");
}

int modifierUnKart(Kart *k) {
    Kart copie;
    int ok = 0;
    if (k == NULL) return 0;
    copie = *k;

    copie.max_courses = lireEntier("Nouveau max_courses avant revision (>= 1) : ", 1, 1000, &ok);
    if (!ok) return 0;

    copie.cout_revision = lireMontant("Nouveau cout_revision (pieces >= 0) : ", 0.0, 100000.0, &ok);
    if (!ok) return 0;

    if (copie.etat == LIBRE && copie.compteur_courses >= copie.max_courses) {
        copie.etat = ATTENTE_REVISION;
    } else if (copie.etat == ATTENTE_REVISION) {
        printf("Note : le kart reste 'attente_revision' jusqu'a execution de reviserKart().\n");
    }

    *k = copie;
    return 1;
}

Kart* chercherKartParId(Kart *tete, int id) {
    Kart *c = tete;
    while (c != NULL) {
        if (c->identifiant == id) return c;
        c = c->suivant;
    }
    return NULL;
}

Kart* chercherKartParCategorie(Kart *tete, int idCat) {
    Kart *c = tete;
    while (c != NULL) {
        if (c->id_categorie == idCat) return c;
        c = c->suivant;
    }
    return NULL;
}

void ajouterKart(Kart **tete, Categorie *categories, StatsFinancieres *fin) {
    int ok = 0;
    if (categories == NULL) {
        printf("Erreur : creez d'abord au moins une categorie.\n");
        return;
    }

    afficherCategories(categories);
    int idCat = lireEntier("ID de la categorie associee a ce kart : ", 1, INT_MAX, &ok);
    if (!ok) return;

    if (chercherCategorieParId(categories, idCat) == NULL) {
        printf("Erreur : categorie introuvable.\n");
        return;
    }
    if (chercherKartParCategorie(*tete, idCat) != NULL) {
        printf("Erreur : un kart est deja affecte a cette categorie (1 kart max par categorie).\n");
        return;
    }

    double prixAchat = lireMontant("Prix d'achat du kart (pieces > 0) : ", 0.01, 1000000.0, &ok);
    if (!ok) return;

    if (fin->solde + 1e-6 < prixAchat) {
        printf("Fonds insuffisants dans la caisse (Solde : %.2f pieces).\n", fin->solde);
        return;
    }

    Kart temp;
    if (!saisirKart(nextIdKart, idCat, prixAchat, &temp)) return;

    Kart *nouveau = (Kart*)malloc(sizeof(Kart));
    if (nouveau == NULL) {
        printf("Erreur : memoire insuffisante.\n");
        return;
    }
    *nouveau = temp;
    nouveau->suivant = NULL;
    nextIdKart++;

    fin->solde -= prixAchat;
    if (fin->solde < 0.0) fin->solde = 0.0;
    fin->total_achats_karts += prixAchat;

    if (*tete == NULL) {
        *tete = nouveau;
    } else {
        Kart *c = *tete;
        while (c->suivant != NULL) c = c->suivant;
        c->suivant = nouveau;
    }

    printf("Kart #%d achete et ajoute ! Nouveau solde caisse : %.2f pieces.\n",
           nouveau->identifiant, fin->solde);
}

void afficherKarts(const Kart *tete) {
    if (tete == NULL) {
        printf("Aucun kart dans le parc.\n");
        return;
    }
    printf("\n--- PARC DES KARTS ---\n");
    const Kart *k = tete;
    while (k != NULL) {
        afficherKart(k);
        k = k->suivant;
    }
}

void afficherUnKart(const Kart *tete) {
    int ok = 0;
    if (tete == NULL) {
        printf("Aucun kart dans le parc.\n");
        return;
    }
    int id = lireEntier("ID du kart : ", 1, INT_MAX, &ok);
    if (!ok) return;

    const Kart *k = tete;
    while (k != NULL && k->identifiant != id) k = k->suivant;
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    afficherKart(k);
}

void modifierKart(Kart *tete) {
    int ok = 0;
    if (tete == NULL) {
        printf("Aucun kart a modifier.\n");
        return;
    }
    afficherKarts(tete);
    int id = lireEntier("ID du kart a modifier : ", 1, INT_MAX, &ok);
    if (!ok) return;

    Kart *k = chercherKartParId(tete, id);
    if (k == NULL) {
        printf("Kart introuvable.\n");
        return;
    }
    if (!modifierUnKart(k)) return;
    printf("Kart #%d modifie avec succes.\n", k->identifiant);
}

int sauvegarderKarts(const Kart *tete) {
    const char *tmpPath = FICHIER_KARTS ".tmp";
    FILE *f = fopen(tmpPath, "w");
    if (f == NULL) return 0;

    ecrireLigneCompteur(f, nextIdKart);
    const Kart *k = tete;
    while (k != NULL) {
        fprintf(f, "%d;%d;%d;%d;%.2f;%.2f;%s;%d;%lld;%lld\n",
                k->identifiant, k->id_categorie, k->max_courses, k->compteur_courses,
                k->prix, k->cout_revision, etatKartVersTexte(k->etat),
                k->course_en_cours, (long long)k->date_disponibilite,
                (long long)k->date_ajout);
        k = k->suivant;
    }
    int erreur = ferror(f);
    if (fclose(f) != 0 || erreur) {
        remove(tmpPath);
        return 0;
    }
    return remplacerFichierAtomique(tmpPath, FICHIER_KARTS);
}

int chargerKarts(Kart **tete) {
    FILE *f = fopen(FICHIER_KARTS, "r");
    if (f == NULL) return 1;

    char ligne[TAILLE_LIGNE];
    char etat[25];
    long long dateDispo;
    long long dateAjout;
    Kart temp;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        rognerFinLigne(ligne);
        if (ligne[0] == '\0') continue;
        if (lireLigneCompteur(ligne, &nextIdKart)) continue;

        dateAjout = 0;
        int n = sscanf(ligne, "%d;%d;%d;%d;%lf;%lf;%24[^;];%d;%lld;%lld",
                       &temp.identifiant, &temp.id_categorie, &temp.max_courses, &temp.compteur_courses,
                       &temp.prix, &temp.cout_revision, etat, &temp.course_en_cours, &dateDispo, &dateAjout);
        if (n < 9) {
            continue;
        }
        if (temp.identifiant < 1 || temp.id_categorie < 1 ||
            temp.max_courses < 1 || temp.compteur_courses < 0 ||
            !isfinite(temp.prix) || temp.prix <= 0.0 ||
            !isfinite(temp.cout_revision) || temp.cout_revision < 0.0) {
            continue;
        }
        if (chercherKartParId(*tete, temp.identifiant) != NULL) continue;
        if (chercherKartParCategorie(*tete, temp.id_categorie) != NULL) continue;

        temp.etat = texteVersEtatKart(etat);
        temp.date_disponibilite = (time_t)dateDispo;
        temp.date_ajout = (n == 10 && dateAjout > 0) ? (time_t)dateAjout : time(NULL);

        if (temp.identifiant >= nextIdKart) {
            nextIdKart = temp.identifiant + 1;
        }
        Kart *nouveau = (Kart*)malloc(sizeof(Kart));
        if (nouveau == NULL) {
            fclose(f);
            return 0;
        }
        *nouveau = temp;
        nouveau->suivant = NULL;

        if (*tete == NULL) *tete = nouveau;
        else {
            Kart *c = *tete;
            while (c->suivant != NULL) c = c->suivant;
            c->suivant = nouveau;
        }
    }
    fclose(f);
    return 1;
}

void libererKarts(Kart **tete) {
    Kart *c = *tete;
    while (c != NULL) {
        Kart *suiv = c->suivant;
        free(c);
        c = suiv;
    }
    *tete = NULL;
}

#include "Kart.h"

static int nextIdKart = 1;

int minutesRestantes(time_t fin) {
    double sec = difftime(fin, time(NULL));
    if (sec <= 0.0) return 0;
    return (int)ceil(sec / 60.0);
}

int creerKart(int id, int idCat, double prixAchat, Kart *out) {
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
    Kart copie = *k;
    int ok = 0;

    copie.max_courses = lireEntier("Nouveau max_courses avant revision (>= 1) : ", 1, 1000, &ok);
    if (!ok) return 0;

    copie.cout_revision = lireMontant("Nouveau cout_revision (pieces >= 0) : ", 0.0, 100000.0, &ok);
    if (!ok) return 0;

    if (copie.etat == LIBRE && copie.compteur_courses >= copie.max_courses) {
        copie.etat = ATTENTE_REVISION;
    } else if (copie.etat == ATTENTE_REVISION) {
        printf("Note : le kart reste 'attente_revision' jusqu'a execution d'une revision.\n");
    }

    *k = copie;
    return 1;
}

void afficherKarts(const Kart tab[], int nb) {
    if (nb <= 0) {
        printf("Aucun kart dans le parc.\n");
        return;
    }
    printf("\n--- PARC DES KARTS ---\n");
    for (int i = 0; i < nb; i++) {
        afficherKart(&tab[i]);
    }
}

int chercherIndexKartParId(const Kart tab[], int nb, int id) {
    for (int i = 0; i < nb; i++) {
        if (tab[i].identifiant == id) return i;
    }
    return -1;
}

int chercherIndexKartParCategorie(const Kart tab[], int nb, int idCat) {
    for (int i = 0; i < nb; i++) {
        if (tab[i].id_categorie == idCat) return i;
    }
    return -1;
}

void ajouterKart(Kart tab[], int *nb, const Categorie categories[], int nbCategories, double *caisse) {
    int ok = 0;
    if (*nb >= MAX_KARTS) {
        printf("Erreur : capacite maximale (%d karts) atteinte.\n", MAX_KARTS);
        return;
    }
    if (nbCategories <= 0) {
        printf("Erreur : creez d'abord au moins une categorie.\n");
        return;
    }

    afficherCategories(categories, nbCategories);
    int idCat = lireEntier("ID de la categorie associee a ce kart : ", 1, INT_MAX, &ok);
    if (!ok) return;

    if (chercherIndexCategorieParId(categories, nbCategories, idCat) < 0) {
        printf("Erreur : categorie introuvable.\n");
        return;
    }
    if (chercherIndexKartParCategorie(tab, *nb, idCat) >= 0) {
        printf("Erreur : un kart est deja affecte a cette categorie (1 kart max par categorie).\n");
        return;
    }

    double prixAchat = lireMontant("Prix d'achat du kart (pieces > 0) : ", 0.01, 1000000.0, &ok);
    if (!ok) return;

    if (*caisse + 1e-6 < prixAchat) {
        printf("Fonds insuffisants dans la caisse (Solde : %.2f pieces).\n", *caisse);
        return;
    }

    Kart k;
    if (!creerKart(nextIdKart, idCat, prixAchat, &k)) return;

    nextIdKart++;
    *caisse -= prixAchat;
    if (*caisse < 0.0) *caisse = 0.0;
    tab[*nb] = k;
    (*nb)++;

    printf("Kart #%d achete et ajoute ! Nouveau solde caisse : %.2f pieces.\n",
           k.identifiant, *caisse);
}

void afficherUnKart(const Kart tab[], int nb) {
    int ok = 0;
    if (nb <= 0) {
        printf("Aucun kart dans le parc.\n");
        return;
    }
    int id = lireEntier("ID du kart : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexKartParId(tab, nb, id);
    if (idx < 0) {
        printf("Kart introuvable.\n");
        return;
    }
    afficherKart(&tab[idx]);
}

void modifierKart(Kart tab[], int nb) {
    int ok = 0;
    if (nb <= 0) {
        printf("Aucun kart a modifier.\n");
        return;
    }
    afficherKarts(tab, nb);
    int id = lireEntier("ID du kart a modifier : ", 1, INT_MAX, &ok);
    if (!ok) return;

    int idx = chercherIndexKartParId(tab, nb, id);
    if (idx < 0) {
        printf("Kart introuvable.\n");
        return;
    }
    if (!modifierUnKart(&tab[idx])) return;
    printf("Kart #%d modifie avec succes.\n", tab[idx].identifiant);
}

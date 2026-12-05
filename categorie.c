#include "categorie.h"

Categorie* chercherCategorieParId(Categorie *tete, int id) {
    Categorie *courant = tete;
    while (courant != NULL) {
        if (courant->identifiant == id) return courant;
        courant = courant->suivant;
    }
    return NULL;
}

void ajouterCategorie(Categorie **tete) {
    Categorie *nouveau = (Categorie*)malloc(sizeof(Categorie));
    if (nouveau == NULL) return;

    printf("Nom de la categorie (Sprint, Endurance, Junior...) : ");
    fgets(nouveau->nom, sizeof(nouveau->nom), stdin);
    nouveau->nom[strcspn(nouveau->nom, "\n")] = '\0';

    printf("Prix d'inscription (pieces) : ");
    scanf("%f", &nouveau->prix_inscription);
    viderBuffer();

    printf("Duree de reservation (minutes) : ");
    scanf("%d", &nouveau->duree_reservation);
    viderBuffer();

    printf("Niveau requis (Debutant / Intermediaire / Expert) : ");
    fgets(nouveau->niveau, sizeof(nouveau->niveau), stdin);
    nouveau->niveau[strcspn(nouveau->niveau, "\n")] = '\0';

    nouveau->suivant = NULL;

    // Auto-generation de l'identifiant
    if (*tete == NULL) {
        nouveau->identifiant = 1;
        *tete = nouveau;
    } else {
        Categorie *courant = *tete;
        while (courant->suivant != NULL) courant = courant->suivant;
        nouveau->identifiant = courant->identifiant + 1;
        courant->suivant = nouveau;
    }

    printf("Categorie #%d (%s) ajoutee avec succes !\n", nouveau->identifiant, nouveau->nom);
}

void afficherCategories(Categorie *tete) {
    if (tete == NULL) {
        printf("Aucune categorie enregistree.\n");
        return;
    }
    printf("\n--- LISTE DES CATEGORIES ---\n");
    Categorie *c = tete;
    while (c != NULL) {
        printf("ID: %d | Nom: %-15s | Prix: %.2f | Duree: %d min | Niveau: %s\n",
               c->identifiant, c->nom, c->prix_inscription, c->duree_reservation, c->niveau);
        c = c->suivant;
    }
}

void afficherUneCategorie(Categorie *tete) {
    int id;
    printf("ID de la categorie a afficher : ");
    scanf("%d", &id);
    viderBuffer();

    Categorie *c = chercherCategorieParId(tete, id);
    if (c == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }
    printf("ID: %d | Nom: %s | Prix: %.2f | Duree: %d min | Niveau: %s\n",
           c->identifiant, c->nom, c->prix_inscription, c->duree_reservation, c->niveau);
}

void modifierCategorie(Categorie *tete) {
    int id;
    printf("ID de la categorie a modifier : ");
    scanf("%d", &id);
    viderBuffer();

    Categorie *c = chercherCategorieParId(tete, id);
    if (c == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }

    printf("Nouveau nom (%s) : ", c->nom);
    fgets(c->nom, sizeof(c->nom), stdin);
    c->nom[strcspn(c->nom, "\n")] = '\0';

    printf("Nouveau prix d'inscription (%.2f) : ", c->prix_inscription);
    scanf("%f", &c->prix_inscription);
    viderBuffer();

    printf("Nouvelle duree de reservation (%d min) : ", c->duree_reservation);
    scanf("%d", &c->duree_reservation);
    viderBuffer();

    printf("Nouveau niveau (%s) : ", c->niveau);
    fgets(c->niveau, sizeof(c->niveau), stdin);
    c->niveau[strcspn(c->niveau, "\n")] = '\0';

    printf("Categorie #%d modifiee avec succes.\n", c->identifiant);
}

void supprimerCategorie(Categorie **tete) {
    int id;
    printf("ID de la categorie a supprimer : ");
    scanf("%d", &id);
    viderBuffer();

    Categorie *courant = *tete, *prec = NULL;
    while (courant != NULL && courant->identifiant != id) {
        prec = courant;
        courant = courant->suivant;
    }
    if (courant == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }
    if (prec == NULL) *tete = courant->suivant;
    else prec->suivant = courant->suivant;

    free(courant);
    printf("Categorie #%d supprimee.\n", id);
}

void sauvegarderCategories(Categorie *tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "w");
    if (f == NULL) return;
    Categorie *c = tete;
    while (c != NULL) {
        fprintf(f, "%d;%s;%.2f;%d;%s\n",
                c->identifiant, c->nom, c->prix_inscription, c->duree_reservation, c->niveau);
        c = c->suivant;
    }
    fclose(f);
}

void chargerCategories(Categorie **tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "r");
    if (f == NULL) return;

    Categorie temp;
    while (fscanf(f, "%d;%49[^;];%f;%d;%29[^\n]\n",
                  &temp.identifiant, temp.nom, &temp.prix_inscription,
                  &temp.duree_reservation, temp.niveau) == 5) {
        Categorie *nouveau = (Categorie*)malloc(sizeof(Categorie));
        if (nouveau == NULL) break;
        *nouveau = temp;
        nouveau->suivant = NULL;

        if (*tete == NULL) *tete = nouveau;
        else {
            Categorie *c = *tete;
            while (c->suivant != NULL) c = c->suivant;
            c->suivant = nouveau;
        }
    }
    fclose(f);
}

void libererCategories(Categorie **tete) {
    Categorie *courant = *tete;
    while (courant != NULL) {
        Categorie *suiv = courant->suivant;
        free(courant);
        courant = suiv;
    }
    *tete = NULL;
}

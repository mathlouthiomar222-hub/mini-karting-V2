#include "categorie.h"

void ajouterCategorie(Categorie **tete) {
    Categorie *nouveau = (Categorie*)malloc(sizeof(Categorie));
    if (nouveau == NULL) {
        printf("Erreur d'allocation memoire !\n");
        return;
    }

    // Saisie des informations
    printf("Libelle de la categorie : ");
    scanf(" %[^\n]", nouveau->libelle);
    printf("Puissance (cc) : ");
    scanf("%d", &nouveau->puissance);
    printf("Tarif de la session : ");
    scanf("%f", &nouveau->tarif);
    nouveau->suivant = NULL;

    // Insertion en fin de liste + génération d'ID unique
    if (*tete == NULL) {
        nouveau->identifiant = 1;
        *tete = nouveau;
    } else {
        Categorie *courant = *tete;
        while (courant->suivant != NULL) {
            courant = courant->suivant;
        }
        nouveau->identifiant = courant->identifiant + 1;
        courant->suivant = nouveau;
    }

    printf("Categorie ajoutee avec succes (ID : %d).\n", nouveau->identifiant);
}

void afficherCategories(Categorie *tete) {
    if (tete == NULL) {
        printf("Aucune categorie enregistree.\n");
        return;
    }
    Categorie *courant = tete;
    while (courant != NULL) {
        printf("ID: %d | %s | %d cc | %.2f DT\n",
               courant->identifiant, courant->libelle, courant->puissance, courant->tarif);
        courant = courant->suivant;
    }
}

Categorie* chercherCategorieParId(Categorie *tete, int id) {
    Categorie *courant = tete;
    while (courant != NULL) {
        if (courant->identifiant == id) {
            return courant; // Retourne l'adresse du maillon trouvé
        }
        courant = courant->suivant;
    }
    return NULL; // Introuvable (remplace le -1 de la V1)
}

void supprimerCategorie(Categorie **tete, int id) {
    if (*tete == NULL) return;

    Categorie *courant = *tete;
    Categorie *precedent = NULL;

    while (courant != NULL && courant->identifiant != id) {
        precedent = courant;
        courant = courant->suivant;
    }

    if (courant == NULL) {
        printf("Categorie introuvable.\n");
        return;
    }

    // Relier le précédent au suivant
    if (precedent == NULL) {
        *tete = courant->suivant; // Suppression en tête
    } else {
        precedent->suivant = courant->suivant; // Suppression au milieu ou à la fin
    }

    free(courant); // Libération de la mémoire !
    printf("Categorie supprimee.\n");
}

void sauvegarderCategories(Categorie *tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "w");
    if (f == NULL) {
        printf("Erreur ouverture fichier categories en ecriture.\n");
        return;
    }
    Categorie *courant = tete;
    while (courant != NULL) {
        fprintf(f, "%d;%s;%d;%.2f\n",
                courant->identifiant, courant->libelle, courant->puissance, courant->tarif);
        courant = courant->suivant;
    }
    fclose(f);
}

void chargerCategories(Categorie **tete) {
    FILE *f = fopen(FICHIER_CATEGORIES, "r");
    if (f == NULL) return; // Pas encore de fichier au premier lancement

    Categorie temp;
    while (fscanf(f, "%d;%49[^;];%d;%f\n",
                  &temp.identifiant, temp.libelle, &temp.puissance, &temp.tarif) == 4) {
        Categorie *nouveau = (Categorie*)malloc(sizeof(Categorie));
        if (nouveau == NULL) break;
        *nouveau = temp;
        nouveau->suivant = NULL;

        if (*tete == NULL) {
            *tete = nouveau;
        } else {
            Categorie *courant = *tete;
            while (courant->suivant != NULL) courant = courant->suivant;
            courant->suivant = nouveau;
        }
    }
    fclose(f);
}

void libererCategories(Categorie **tete) {
    Categorie *courant = *tete;
    while (courant != NULL) {
        Categorie *aSupprimer = courant;
        courant = courant->suivant;
        free(aSupprimer);
    }
    *tete = NULL;
}


// === fichier: dll_circulaire.c ===
/*
  Exercice INF231 - Question 5
  Insertion en tête et en queue dans une liste doublement chaînée circulaire

  Commentaires écrits de façon naturelle pour le TD.
  Compilation: gcc dll_circulaire.c -o dll_circulaire
  Exécution: ./dll_circulaire
*/

#include <stdio.h>
#include <stdlib.h>

// Définition d'un noeud pour la liste doublement chaînée circulaire
typedef struct DNode {
    int data;
    struct DNode *next;
    struct DNode *prev;
} DNode;

// Affichage avant (dans le sens des next)
void afficher_avant(DNode *tail) {
    if (tail == NULL) {
        printf("La liste est vide.\\n");
        return;
    }
    DNode *tete = tail->next;
    DNode *courant = tete;
    printf("Avant: ");
    do {
        printf("%d ", courant->data);
        courant = courant->next;
    } while (courant != tete);
    printf("\\n");
}

// Affichage arrière (dans le sens des prev)
void afficher_arriere(DNode *tail) {
    if (tail == NULL) {
        printf("La liste est vide.\\n");
        return;
    }
    DNode *courant = tail;
    DNode *start = tail;
    printf("Arriere: ");
    do {
        printf("%d ", courant->data);
        courant = courant->prev;
    } while (courant != start);
    printf("\\n");
}

// Insertion en tête
DNode* inserer_tete(DNode *tail, int valeur) {
    DNode *nouveau = malloc(sizeof(DNode));
    if (!nouveau) {
        perror("Erreur malloc");
        exit(EXIT_FAILURE);
    }
    nouveau->data = valeur;
    if (tail == NULL) {
        nouveau->next = nouveau;
        nouveau->prev = nouveau;
        tail = nouveau;
    } else {
        DNode *tete = tail->next;
        nouveau->next = tete;
        nouveau->prev = tail;
        tete->prev = nouveau;
        tail->next = nouveau; // nouveau devient la tête
    }
    return tail;
}

// Insertion en queue
DNode* inserer_queue(DNode *tail, int valeur) {
    tail = inserer_tete(tail, valeur);
    tail = tail->next; // avancer tail pour que le nouvel élément devienne la queue
    return tail;
}

// Libération mémoire
void liberer(DNode *tail) {
    if (tail == NULL) return;
    DNode *tete = tail->next;
    DNode *courant = tete;
    DNode *suivant;
    do {
        suivant = courant->next;
        free(courant);
        courant = suivant;
    } while (courant != tete);
}

int main() {
    DNode *tail = NULL;
    int choix, x;

    printf("Exercice 5 : Liste doublement chaînée circulaire\\n");
    while (1) {
        printf("\\n1. Insertion en tête\\n2. Insertion en queue\\n3. Afficher avant\\n4. Afficher arrière\\n5. Quitter\\nVotre choix: ");
        if (scanf("%d", &choix) != 1) break;

        switch (choix) {
            case 1:
                printf("Valeur: ");
                scanf("%d", &x);
                tail = inserer_tete(tail, x);
                break;
            case 2:
                printf("Valeur: ");
                scanf("%d", &x);
                tail = inserer_queue(tail, x);
                break;
            case 3:
                afficher_avant(tail);
                break;
            case 4:
                afficher_arriere(tail);
                break;
            case 5:
                liberer(tail);
                printf("Fin du programme.\\n");
                return 0;
            default:
                printf("Choix invalide.\\n");
        }
    }
    return 0;
}

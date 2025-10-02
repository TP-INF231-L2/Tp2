
// === fichier: sll_circulaire.c ===
/*
  Exercice INF231 - Question 4
  Insertion en tête et en queue dans une liste simplement chaînée circulaire

  Commentaires rédigés de façon naturelle comme en TD.
  Compilation: gcc sll_circulaire.c -o sll_circulaire
  Exécution: ./sll_circulaire
*/

#include <stdio.h>
#include <stdlib.h>

// Structure d'un noeud d'une liste simplement chaînée circulaire
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Afficher la liste circulaire en partant de la tête
void afficher(Node *tail) {
    if (tail == NULL) {
        printf("La liste est vide.\n");
        return;
    }
    Node *courant = tail->next; // la tête
    printf("Liste: ");
    do {
        printf("%d ", courant->data);
        courant = courant->next;
    } while (courant != tail->next);
    printf("\n");
}

// Insertion en tête
Node* inserer_tete(Node *tail, int valeur) {
    Node *nouveau = malloc(sizeof(Node));
    if (!nouveau) {
        perror("Erreur malloc");
        exit(EXIT_FAILURE);
    }
    nouveau->data = valeur;
    if (tail == NULL) {
        // Premier élément
        nouveau->next = nouveau;
        tail = nouveau;
    } else {
        nouveau->next = tail->next;
        tail->next = nouveau; // devient la nouvelle tête
    }
    return tail;
}

// Insertion en queue
Node* inserer_queue(Node *tail, int valeur) {
    tail = inserer_tete(tail, valeur);
    tail = tail->next; // avancer pour que le nouvel élément soit la queue
    return tail;
}

// Libération mémoire
void liberer(Node *tail) {
    if (tail == NULL) return;
    Node *tete = tail->next;
    Node *courant = tete;
    Node *suivant;
    do {
        suivant = courant->next;
        free(courant);
        courant = suivant;
    } while (courant != tete);
}

int main() {
    Node *tail = NULL;
    int choix, x;

    printf("Exercice 4 : Liste simplement chaînée circulaire\n");
    while (1) {
        printf("\n1. Insertion en tête\n2. Insertion en queue\n3. Afficher\n4. Quitter\nVotre choix: ");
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
                afficher(tail);
                break;
            case 4:
                liberer(tail);
                printf("Fin du programme.\n");
                return 0;
            default:
                printf("Choix invalide.\n");
        }
    }
    return 0;
}

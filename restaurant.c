#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "restaurant.h"

int numarNoduri(restaurant* root) {
    if (root == NULL) return 0;
    return 1 + numarNoduri(root->left) + numarNoduri(root->right);
}

int inaltimeArbore(restaurant* root) {
    if (root == NULL) return 0;
    int hL = inaltimeArbore(root->left);
    int hR = inaltimeArbore(root->right);
    return 1 + (hL > hR ? hL : hR);
}

restaurant* creeazaNod() {
    restaurant* newNode = (restaurant*)malloc(sizeof(restaurant));
    if (!newNode) return NULL;
    printf("Denumirea: "); scanf("%s", newNode->denumirea);
    printf("Adresa: ");    scanf("%s", newNode->adresa);
    printf("Telefon: ");   scanf("%s", newNode->telefonul);
    printf("Categoria: "); scanf("%s", newNode->categoria);
    printf("Locuri: ");    scanf("%d", &newNode->locuri);
    printf("Specializarea: "); scanf("%s", newNode->specializarea);
    newNode->left = newNode->right = NULL;
    return newNode;
}

restaurant* inserareRecursiva(restaurant* root, restaurant* newNode) {
    if (root == NULL) return newNode;
    if (numarNoduri(root->left) <= numarNoduri(root->right)) {
        root->left = inserareRecursiva(root->left, newNode);
    } else {
        root->right = inserareRecursiva(root->right, newNode);
    }
    return root;
}

void afiseazaArboreRecursiv(restaurant* root) {
    if (root == NULL) return;
    
    printf("%-15s | %-15s | %-10s | %-8s | %-4d | %-12s | %p | %p | %p\n", 
           root->denumirea, root->adresa, root->telefonul, root->categoria, 
           root->locuri, root->specializarea, 
           (void*)root, (void*)root->left, (void*)root->right);
    
    afiseazaArboreRecursiv(root->left);
    afiseazaArboreRecursiv(root->right);
}

restaurant* cautaNodRecursiv(restaurant* root, char* nume) {
    if (root == NULL || strcmp(root->denumirea, nume) == 0) return root;
    restaurant* gasit = cautaNodRecursiv(root->left, nume);
    if (gasit) return gasit;
    return cautaNodRecursiv(root->right, nume);
}

void modificaNod(restaurant* node) {
    if (!node) return;
    printf("\n--- Modificare date ---\n");
    printf("Noua Denumire: "); scanf("%s", node->denumirea);
    printf("Noua Adresa: "); scanf("%s", node->adresa);
    printf("Noul Telefon: "); scanf("%s", node->telefonul);
    printf("Noua Categorie: "); scanf("%s", node->categoria);
    printf("Noul nr locuri: "); scanf("%d", &node->locuri);
    printf("Noua specializare: "); scanf("%s", node->specializarea);
    printf("Actualizat cu succes.\n");
}

void elibereazaMemorieRecursiv(restaurant** root) {
    if (*root == NULL) return;
    elibereazaMemorieRecursiv(&((*root)->left));
    elibereazaMemorieRecursiv(&((*root)->right));
    free(*root);
    *root = NULL;
}
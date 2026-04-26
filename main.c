#include <stdio.h>
#include <stdlib.h>
#include "restaurant.h"

int main() {
    restaurant *root = NULL;
    int optiune, n, i;
    char buffer[50];

    do {
        printf("\n======= MENIU =======\n");
        printf("1. Adauga N restaurante\n2. Afisare arbore\n3. Cautare nod\n4. Modificare informatie\n5. Numar restaurante\n6. Inaltime arbore\n7. Eliberare memorie\n0. Iesire\n");
        printf("Alegeti: ");
        if (scanf("%d", &optiune) != 1) {
            while(getchar() != '\n');
            continue;
        }

        switch (optiune) {
            case 1:
                printf("Cate restaurante doriti sa introduceti? ");
                scanf("%d", &n);
                for(i = 0; i < n; i++) {
                    printf("\n--- Date pentru restaurantul %d ---\n", i + 1);
                    restaurant* newNode = creeazaNod();
                    root = inserareRecursiva(root, newNode);
                }
                break;
            case 2:
                if (root == NULL) {
                    printf("Arbore gol.\n");
                } else {
                    printf("\n%-15s | %-15s | %-10s | %-8s | %-4s | %-12s | %-16s | %-16s | %-16s\n", 
                           "DENUMIRE", "ADRESA FIZ.", "TELEFON", "CATEG.", "LOC", "SPECIALIZARE", "ADDR NOD", "FIU ST.", "FIU DR.");
                    printf("------------------------------------------------------------------------------------------------------------------------------------------------------\n");
                    afiseazaArboreRecursiv(root);
                }
                break;
            case 3:
                printf("Denumirea pentru cautare: "); scanf("%s", buffer);
                restaurant* g = cautaNodRecursiv(root, buffer);
                if (g) {
                    printf("\n--- Detalii Nod ---\n");
                    printf("Adresa:   %p\n", (void*)g);
                    printf("Denumire: %s\n", g->denumirea);
                    printf("Adresa F: %s\n", g->adresa);
                    printf("Telefon:  %s\n", g->telefonul);
                    printf("Categ:    %s\n", g->categoria);
                    printf("Locuri:   %d\n", g->locuri);
                    printf("Spec:     %s\n", g->specializarea);
                    printf("Fiu St:   %p\n", (void*)g->left);
                    printf("Fiu Dr:   %p\n", (void*)g->right);
                } else printf("Negasit.\n");
                break;
            case 4:
                printf("Denumirea nodului de modificat: "); scanf("%s", buffer);
                restaurant* deModificat = cautaNodRecursiv(root, buffer);
                if (deModificat) modificaNod(deModificat);
                else printf("Nodul nu a fost gasit.\n");
                break;
            case 5: 
                printf("Total restaurante: %d\n", numarNoduri(root)); 
                break;
            case 6: 
                printf("Inaltime: %d\n", inaltimeArbore(root)); 
                break;
            case 7: 
                elibereazaMemorieRecursiv(&root); 
                printf("Memorie eliberata.\n"); 
                break;
            case 0: 
                elibereazaMemorieRecursiv(&root); 
                break;
        }
    } while (optiune != 0);

    return 0;
}
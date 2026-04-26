#ifndef RESTAURANT_H
#define RESTAURANT_H

typedef struct restaurant {
    char denumirea[50];
    char adresa[50];
    char telefonul[50];
    char categoria[50];
    int locuri;
    char specializarea[50];
    struct restaurant *left;
    struct restaurant *right;
} restaurant;

int numarNoduri(restaurant* root);
int inaltimeArbore(restaurant* root);
restaurant* creeazaNod();
restaurant* inserareRecursiva(restaurant* root, restaurant* newNode);
void afiseazaArboreRecursiv(restaurant* root);
restaurant* cautaNodRecursiv(restaurant* root, char* nume);
void modificaNod(restaurant* node);
void elibereazaMemorieRecursiv(restaurant** root);

#endif
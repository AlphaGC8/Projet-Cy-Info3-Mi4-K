#include <stdio.h>
#include <stdlib.h>

typedef struct Chainon{
        int age;
        int nb[2][3];
        struct Chainon* suivant;
} Chainon;

typedef Chainon* PChainon;   

#ifndef AGE_DATA_H
#define AGE_DATA_H

#include <stdio.h>

typedef struct Chainon{
    int age;
    int nb[2][3];
    struct Chainon* suivant;
} Chainon;

typedef Chainon* PChainon;

PChainon creerChainon(int age);

PChainon chargerChainon(PChainon tete, FILE* f);

PChainon rechercherChainon(PChainon tete, int age, int* n);

float pourcentage(int partie, int total);

int effectif(PChainon p, int filtre1, int filtre2);

void afficherChainon(PChainon tete, int filtre1, int filtre2, int ecart);

void menuAgeData(PChainon tete);

void libererListe(PChainon tete);

int ageData(char nomFichier[]);

void vide_buffer(void);

#endif

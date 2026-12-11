#include "../include/bibliotheque.h"

typedef struct Chainon{
    int age;
    // Tableau des effectifs : 2 genres et 3 roles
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

int ageData(FILE * f);

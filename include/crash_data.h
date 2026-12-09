#include <stdio.h>

#define CALCUL_ID 100000000.0

typedef struct ChainonVictime{
    int type;
    int genre;
    int age;
    int gravite;
    struct ChainonVictime *suivant;
}ChainonVictime;

typedef struct ChainonVehicule{
    int vehicule_id;
    int trajet;
    ChainonVictime *tete; 
    struct  ChainonVehicule *suivant;
}ChainonVehicule;

typedef struct AvlCollision{
    double id_collision;
    int eq;
    ChainonVehicule *tete;
    struct AvlCollision *fg;
    struct AvlCollision *fd;
}AvlCollision;

int max(int a, int b);
int min(int a, int b);
int max3(int a, int b, int c);
int min3(int a, int b, int c);

AvlCollision* initialiserAVL(double id, int vehicule_id, int trajet, int type, int genre, int age, int gravite);

AvlCollision* rotationDroite(AvlCollision* a);
AvlCollision* rotationGauche(AvlCollision* a);

AvlCollision* doubleDroite(AvlCollision* a);
AvlCollision* doubleGauche(AvlCollision* a);

AvlCollision* equilibrerAVL(AvlCollision* a);
AvlCollision* insertionAVL(AvlCollision* a,double id, int *h, int vehicule_id, int trajet, int type, int genre, int age, int gravite);
AvlCollision* chargerAvl(AvlCollision* a, FILE* f, int* h);


int hauteurAvl(AvlCollision* a);
AvlCollision* rechercherAVL(AvlCollision* a, double cle);

ChainonVehicule* initialiserVehicule(int vehicule_id, int trajet, int type, int genre, int age, int gravite);
ChainonVehicule* insertionVehicule(ChainonVehicule* tete, int vehicule_id, int trajet, int type, int genre, int age, int gravite);

ChainonVictime* initialiserVictime(int type, int genre, int age, int gravite);
ChainonVictime* insertionVictime(ChainonVictime* tete, int type, int genre, int age, int gravite);

void afficherInfixe(AvlCollision* a);
void afficherAccident(AvlCollision* a);

void libererVictimes(ChainonVictime* tete);
void libererVehicules(ChainonVehicule* tete);
void libererAVL(AvlCollision* a);

void viderBuffer(void);

int demanderEntierBorne(const char *message, int min, int max);
void menuCrashData(AvlCollision* a);

int crashData(char nomFichier[]);
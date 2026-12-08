#include <stdio.h>
#include <stdlib.h>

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

AvlCollision* initialiserAVL(double id, int vehicule_id, int trajet, int type, int genre, int age, int gravite);

AvlCollision* rotationDroite(AvlCollision* a);
AvlCollision* rotationGauche(AvlCollision* a);

AvlCollision* doubleDroite(AvlCollision* a);
AvlCollision* doubleGauche(AvlCollision* a);

AvlCollision* equilibrerAVL(AvlCollision* a);
AvlCollision* insertionAVL(AvlCollision* a,double id, int *h, int vehicule_id, int trajet, int type, int genre, int age, int gravite);

int hauteurAvl(AvlCollision* a);
void afficherInfixe(AvlCollision* a);

ChainonVehicule* initialiserVehicule(int vehicule_id, int trajet, int type, int genre, int age, int gravite);
ChainonVehicule* insertionVehicule(ChainonVehicule* tete, int vehicule_id, int trajet, int type, int genre, int age, int gravite);

int crashData(char nomFichier[]);

ChainonVictime* initialiserVictime(int type, int genre, int age, int gravite);
ChainonVictime* insertionVictime(ChainonVictime* tete, int type, int genre, int age, int gravite);

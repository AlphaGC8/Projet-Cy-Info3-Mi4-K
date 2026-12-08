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

typedef struct AvlColision{
    double id_colision;
    int eq;
    ChainonVehicule *tete;
    struct AvlColision *fg;
    struct AvlColision *fd;
}AvlColision;

AvlColision* initialiserAVL(double id, int vehicule_id, int trajet, int type, int genre, int age, int gravite);

AvlColision* rotationDroite(AvlColision* a);
AvlColision* rotationGauche(AvlColision* a);

AvlColision* doubleDroite(AvlColision* a);
AvlColision* doubleGauche(AvlColision* a);

AvlColision* equilibrerAVL(AvlColision* a);
AvlColision* insertionAVL(AvlColision* a,double id, int *h, int vehicule_id, int trajet, int type, int genre, int age, int gravite);

int hauteurAvl(AvlColision* a);
void afficherInfixe(AvlColision* a);

ChainonVehicule* initialiserVehicule(int vehicule_id, int trajet, int type, int genre, int age, int gravite);
ChainonVehicule* insertionVehicule(ChainonVehicule* tete, int vehicule_id, int trajet, int type, int genre, int age, int gravite);

ChainonVictime* initialiserVictime(int type, int genre, int age, int gravite);
ChainonVictime* insertionVictime(ChainonVictime* tete, int type, int genre, int age, int gravite);
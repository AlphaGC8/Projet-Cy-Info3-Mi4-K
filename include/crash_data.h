#include <stdio.h>
#include <stdlib.h>

typedef struct ChainonVictime{
    int type;
    int genre;
    int age;
    int gravite;
    struct ChainonVehicule *suivant;
}ChainonVictime;

typedef struct ChainonVehicule{
    int vehicule_id;
    int trajet;
    ChainonVictime *tete; 
    struct vehicule *suivant;
}ChainonVehicule;

typedef struct AvlColision{
    double id_colision;
    int eq;
    ChainonVehicule *tete;
    struct avl *fg;
    struct avl *fd;
}AvlColision;

AvlColision* creerAVL(double id);

AvlColision*rotationDroite(AvlColision* a);
AvlColision* rotationGauche(AvlColision* a);

AvlColision* doubleDroite(AvlColision* a);
AvlColision* doubleGauche(AvlColision* a);

AvlColision* equilibrerAVL(AvlColision* a);
AvlColision* insertionAVL(AvlColision* a,int id, int *h);

#include "../include/crash_data.h"
#include <stdio.h>
#include <stdlib.h>

int max(int a, int b){ 
    return (a > b) ? a : b;
}

int min(int a, int b){ 
    return (a < b) ? a : b;
}

int max3(int a, int b, int c){
    return max(a, max(b, c)); 
}

int min3(int a, int b, int c){
    return min(a, min(b, c)); 
}

/*
        Fonction AVL
*/

AvlColision* initialiserAVL(double id, int vehicule_id, int trajet, int type, int genre, int age, int gravite){
    AvlColision* nouv = (AvlColision*)malloc(sizeof(AvlColision));
    if (nouv == NULL) exit(EXIT_FAILURE);

    nouv->id_colision = id;
    nouv->eq = 0;
    nouv->fg = NULL;
    nouv->fd = NULL;
    nouv->tete = initialiserVehicule(vehicule_id, trajet, type, genre, age, gravite);

    return nouv;
}

AvlColision* rotationGauche(AvlColision* a){
    AvlColision* pivot = a->fd;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fd = pivot->fg;
    pivot->fg = a;

    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min3(eq_a - 2, eq_a + eq_p - 2, eq_p -1);

    return pivot;
}

AvlColision* rotationDroite(AvlColision* a){
    AvlColision* pivot = a->fg;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fg = pivot->fd;
    pivot->fd = a;

    a->eq = eq_a - min(eq_p, 0) + 1;
    pivot->eq = max3(eq_a + 2, eq_a - eq_p + 2, eq_p + 1);

    return pivot;
}

AvlColision* doubleGauche(AvlColision* a){
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

AvlColision* doubleDroite(AvlColision* a){
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

AvlColision* equilibrerAVL(AvlColision* a){
    if(a->eq >= 2){
        if(a->fd->eq >= 0){
            return rotationGauche(a);
        }
        else {
            return doubleGauche(a);
        }
    }

    else if(a->eq <= -2){
        if(a->fg->eq <= 0){
            return rotationDroite(a);
        }
        else {
            return doubleDroite(a);
        }
    }
    return a;
}

AvlColision* insertionAVL(AvlColision* a, double e, int *h, int vehicule_id, int trajet, int type, int genre, int age, int gravite){
    if(a == NULL){
        *h = 1;
        return initialiserAVL(e, vehicule_id, trajet, type, genre, age, gravite);
    }
    else if (e < a->id_colision){
        a->fg = insertionAVL(a->fg, e, h, vehicule_id, trajet, type, genre, age, gravite);
        *h = -*h;
    }
    else if (e > a->id_colision){
        a->fd = insertionAVL(a->fd, e, h, vehicule_id, trajet, type, genre, age, gravite);
    }
    else{
        a->tete = insertionVehicule(a->tete, vehicule_id, trajet, type, genre, age, gravite);
        *h = 0;
        return a;
    }
    if(*h != 0){
        a->eq += *h;
        a = equilibrerAVL(a);
        *h = (a->eq == 0) ? 0 : 1;
    }
    return a;
}

AvlColision* chargerAvl(AvlColision* a, FILE* f, int *h){
    double year;
    double idcolision;

    int idvehicule;
    int trajet;
    
    int type;
    int genre;
    int naissance;
    int gravite;

    int tmp2;
    int age;

    fscanf(f, "%*[^\n]\n");
    
    while(fscanf(f, "%lf;%lf;%d;%d;%d;%d;%d;%d;%d", &year, &idcolision, &idvehicule, &tmp2, &type, &gravite, &genre, &naissance, &trajet)==9){
        if(naissance != 0){
            idcolision = ((double)year*CALCUL_ID) + idcolision;
            age = year - naissance;

            a = insertionAVL(a, idcolision, h, idvehicule, trajet, type, genre, age, gravite);
        }
    }
    return a;
}

int hauteurAvl(AvlColision* a){
    if(a == NULL){
        return -1;
    }
    return 1 + max(hauteurAvl(a->fg), hauteurAvl(a->fd));
}

/*
        Fonction Vehicule
*/

ChainonVehicule* initialiserVehicule(int vehicule_id, int trajet, int type, int genre, int age, int gravite){
    ChainonVehicule* nouv = (ChainonVehicule*)malloc(sizeof(ChainonVehicule));
    if (nouv == NULL) exit(EXIT_FAILURE);

    nouv->vehicule_id = vehicule_id;
    nouv->trajet = trajet;
    nouv->suivant = NULL;
    nouv->tete = initialiserVictime(type, genre, age, gravite);

    return nouv;
}

ChainonVehicule* insertionVehicule(ChainonVehicule* tete, int vehicule_id, int trajet, int type, int genre, int age, int gravite){
    ChainonVehicule* courant = tete;
    ChainonVehicule* precedent = NULL;

    while(courant != NULL && courant->vehicule_id < vehicule_id){
        precedent = courant;
        courant = courant->suivant;
    }

    if(courant != NULL && courant->vehicule_id == vehicule_id){
        courant->tete = insertionVictime(courant->tete, type, genre, age, gravite);
        return tete;
    }

    ChainonVehicule* nouv = initialiserVehicule(vehicule_id, trajet, type, genre, age, gravite);
    nouv->suivant = courant;

    if(precedent == NULL){
        return nouv;
    } 

    precedent->suivant = nouv;
    return tete;
}

/*
        Fonction Victime
*/

ChainonVictime* initialiserVictime(int type, int genre, int age, int gravite){
    ChainonVictime* nouv = (ChainonVictime*)malloc(sizeof(ChainonVictime));
    if(nouv == NULL) exit(EXIT_FAILURE);

    nouv->type = type;
    nouv->genre = genre;
    nouv->age = age;
    nouv->gravite = gravite;
    nouv->suivant = NULL;

    return nouv;
}

ChainonVictime* insertionVictime(ChainonVictime* tete, int type, int genre, int age, int gravite) {
    ChainonVictime* nouv = initialiserVictime(type, genre, age, gravite);
    nouv->suivant = tete;
    return nouv;
}

void afficherInfixe(AvlColision* a){
    if(a != NULL){
        afficherInfixe(a->fg);
        printf("ID: %.0f |     eq: %d \n", a->id_colision, a->eq);

        ChainonVehicule* courant = a->tete;

        while(courant != NULL){
            printf("Vehicule ID: %d   | Trajer: %d\n", courant->vehicule_id, courant->trajet);
            ChainonVictime *tmp = courant->tete;
            while(tmp != NULL){
                printf("    Aga: %d | Genre: %d | Type: %d | Gravite: %d\n", tmp->age, tmp->genre, tmp->type, tmp->gravite);
                tmp = tmp->suivant;
            }
            courant = courant->suivant;
        }
        printf("\n");
        afficherInfixe(a->fd);
    }
}

int main(int argc, char ** argv){
    if(argc < 2){
        printf("Usage : %s <fichier.csv>\n", argv[0]);
        return 1;
    }
    
    FILE* f = fopen(argv[1], "r");
    if(f == NULL){
        perror("Erreur d'ouverture fichier");
        exit(EXIT_FAILURE);
    }

    int h = 0;    
    AvlColision *a = NULL;
    
    a = chargerAvl(a, f, &h);
    fclose(f);

    afficherInfixe(a);
    printf("Hauteur de l'AVL: %d\n", hauteurAvl(a));

    return 0;
}
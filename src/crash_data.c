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

AvlCollision* initialiserAVL(double id, int vehicule_id, int trajet, int type, int genre, int age, int gravite){
    AvlCollision* nouv = (AvlCollision*)malloc(sizeof(AvlCollision));
    if (nouv == NULL) exit(EXIT_FAILURE);

    nouv->id_collision = id;
    nouv->eq = 0;
    nouv->fg = NULL;
    nouv->fd = NULL;
    nouv->tete = initialiserVehicule(vehicule_id, trajet, type, genre, age, gravite);

    return nouv;
}

AvlCollision* rotationGauche(AvlCollision* a){
    AvlCollision* pivot = a->fd;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fd = pivot->fg;
    pivot->fg = a;

    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min3(eq_a - 2, eq_a + eq_p - 2, eq_p -1);

    return pivot;
}

AvlCollision* rotationDroite(AvlCollision* a){

    AvlCollision* pivot = a->fg;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fg = pivot->fd;
    pivot->fd = a;

    a->eq = eq_a - min(eq_p, 0) + 1;

    pivot->eq = max3(eq_a + 2,
                    eq_a + eq_p + 2,
                    eq_p + 1);

    return pivot;
}

AvlCollision* doubleGauche(AvlCollision* a){
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

AvlCollision* doubleDroite(AvlCollision* a){
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

AvlCollision* equilibrerAVL(AvlCollision* a){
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

AvlCollision* insertionAVL(AvlCollision* a, double e, int *h, int vehicule_id, int trajet, int type, int genre, int age, int gravite){
    if(a == NULL){
        *h = 1;
        return initialiserAVL(e, vehicule_id, trajet, type, genre, age, gravite);
    }
    else if (e < a->id_collision){
        a->fg = insertionAVL(a->fg, e, h, vehicule_id, trajet, type, genre, age, gravite);
        *h = -*h;
    }
    else if (e > a->id_collision){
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

AvlCollision* chargerAvl(AvlCollision* a, FILE* f, int* h){

    double year;
    double idcollision;

    int idvehicule;
    int trajet;
    int type;
    int genre;
    int naissance;
    int gravite;

    int tmp2;
    int age;
    int lecture;
    char ligne[256];

    // Ignorer la ligne des titres
    if(fgets(ligne, sizeof(ligne), f) == NULL){
        printf("Erreur : fichier vide ou illisible\n");
        exit(1);
    }

    while((lecture = fscanf(f, "%lf;%lf;%d;%d;%d;%d;%d;%d;%d",
          &year, &idcollision, &idvehicule, &tmp2,
          &type, &gravite, &genre, &naissance, &trajet)) == 9){

        // Construction de l'identifiant unique
        idcollision = (year * CALCUL_ID) + idcollision;

        // Verification de l'age
        if(naissance <= 0 || naissance > year ||
           year - naissance > 130){

            age = -1;
        }
        else{
            age = year - naissance;
        }

        // Insertion dans l'AVL
        a = insertionAVL(a, idcollision, h, idvehicule,
                         trajet, type, genre, age, gravite);
    }

    if(lecture != EOF || ferror(f)){
        printf("Erreur de lecture du fichier CSV\n");
        exit(1);
    }

    return a;
}

int hauteurAvl(AvlCollision* a){
    if(a == NULL){
        return -1;
    }
    return 1 + max(hauteurAvl(a->fg), hauteurAvl(a->fd));
}

// Fonction de recherche dans l'AVL
AvlCollision* rechercherAVL(AvlCollision* a, double cle) {
    if (a == NULL || a->id_collision == cle) {
        return a;
    }
    if (cle < a->id_collision) {
        return rechercherAVL(a->fg, cle);
    }
    return rechercherAVL(a->fd, cle);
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

void afficherInfixe(AvlCollision* a){
    if(a != NULL){
        afficherInfixe(a->fg);
        printf("ID: %.0f | eq: %d     |\n", a->id_collision, a->eq);

        ChainonVehicule* courant = a->tete;

        while(courant != NULL){
            printf("Vehicule ID: %d   | Trajet: %d  |\n", courant->vehicule_id, courant->trajet);
            ChainonVictime *tmp = courant->tete;
            while(tmp != NULL){
                if(tmp->age<10){
                    printf("         Age: %d  | Genre: %d   | Type: %d | Gravite: %d\n", tmp->age, tmp->genre, tmp->type, tmp->gravite);
                }else{
                    printf("         Age: %d | Genre: %d   | Type: %d | Gravite: %d\n", tmp->age, tmp->genre, tmp->type, tmp->gravite);
                }
                tmp = tmp->suivant;
            }
            courant = courant->suivant;
        }
        printf("\n");
        afficherInfixe(a->fd);
    }
}

// Niveau 3 : Libère toute la liste des victimes d'un véhicule
void libererVictimes(ChainonVictime* tete) {
    ChainonVictime* tmp;
    while (tete != NULL) {
        tmp = tete->suivant; // On sauvegarde l'adresse du suivant avant de détruire
        free(tete);
        tete = tmp;
    }
}

// Niveau 2 : Libère toute la liste des véhicules d'un accident (et leurs victimes)
void libererVehicules(ChainonVehicule* tete) {
    ChainonVehicule* tmp;
    while (tete != NULL) {
        tmp = tete->suivant;
        libererVictimes(tete->tete); // On libère d'abord les victimes de ce véhicule !
        free(tete);                  // Puis le véhicule lui-même
        tete = tmp;
    }
}

// Niveau 1 : Libère tout l'AVL (parcours postfixe)
void libererAVL(AvlCollision* a) {
    if (a != NULL) {
        libererAVL(a->fg);           // 1. Sous-arbre gauche
        libererAVL(a->fd);           // 2. Sous-arbre droit
        libererVehicules(a->tete);   // 3. Liste des véhicules (et victimes) de cet accident
        free(a);                     // 4. Le nœud de l'accident lui-même
    }
}

void viderBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


void afficherAccident(AvlCollision* a){

    if(a == NULL){
        printf("Aucun accident trouve\n");
        return;
    }

    ChainonVehicule* courant = a->tete;

    while(courant != NULL){

        printf("Vehicule ID: %d | Trajet: %d\n",
               courant->vehicule_id, courant->trajet);

        ChainonVictime* tmp = courant->tete;

        while(tmp != NULL){

            if(tmp->age == -1){
                printf("         Age: Non renseigne");
            }
            else{
                printf("         Age: %3d", tmp->age);
            }

            printf(" | Genre: %d | Type: %d | Gravite: %d\n",
                   tmp->genre, tmp->type, tmp->gravite);

            tmp = tmp->suivant;
        }

        courant = courant->suivant;
    }

    printf("\n");
}

// 2. Demande un entier compris entre min et max (idéal pour les choix de menu et les années)
int demanderEntierBorne(const char *message, int min, int max){

    int valeur;
    int c;
    while(1){
        printf("%s", message);
        if(scanf("%8d", &valeur) == 1){
            c = getchar();
            if((c == '\n' || c == EOF) &&
               valeur >= min && valeur <= max){
                return valeur;
            }
            if(c != '\n' && c != EOF){
                viderBuffer();
            }
        }
        else{
            if(feof(stdin) || ferror(stdin)){
                return -1;
            }
            viderBuffer();
        }
        if(feof(stdin) || ferror(stdin)){
            return -1;
        }
        printf("Erreur : veuillez entrer un nombre entre %d et %d.\n",
               min, max);
    }
}

// 3. Demande un grand entier positif (idéal pour le collision_id de CRASH_DATA)
double demanderDoublePositif(const char *message) {
    double valeur;
    while (1) {
        printf("%s", message);
        if (scanf("%lf", &valeur) == 1 && valeur >= 0) {
            viderBuffer();
            return valeur;
        }
        viderBuffer();
        printf("Erreur : veuillez entrer un identifiant valide.\n");
    }
}

// Boucle interactive appelée depuis le main
void menuCrashData(AvlCollision* racine) {
    int choix;
    do {
        printf("\n=== MENU CRASH_DATA ===\n");
        printf("1. Rechercher un accident\n");
        printf("0. Quitter\n");
        choix = demanderEntierBorne("Votre choix : ", 0, 1);
        printf("\n");

        if (choix == 1) {
            int annee = demanderEntierBorne("Annee de l'accident (2005-2024) : ", 2005, 2024);
            double id = demanderDoublePositif("Numero collision_id (ex: 1) : ");
            
            // Reconstruction exacte de la clé comme dans chargerAvl
            double cle = ((double)annee * CALCUL_ID) + id;
            printf("cle: %.0f\n", cle);
            
            AvlCollision* resultat = rechercherAVL(racine, cle);
            if (resultat == NULL) {
                printf("Aucun accident trouve pour cette annee et cet identifiant.\n");
            } else {
                printf("\n");
                afficherAccident(resultat); // Affiche ses véhicules et ses victimes
            }
            printf("Appuiez sur Entrée pour revenir au menu");
            viderBuffer();
            printf("\n");
        }
    } while (choix != 0);
}

int crashData(char nomFichier[]){

    FILE* f = fopen(nomFichier, "r");

    if(f == NULL){
        printf("Erreur d'ouverture du fichier\n");
        return 1;
    }

    int h = 0;
    AvlCollision* a = NULL;

    a = chargerAvl(a, f, &h);

    fclose(f);

    printf("Hauteur de l'AVL : %d\n", hauteurAvl(a));

    menuCrashData(a);

    libererAVL(a);

    return 0;
}

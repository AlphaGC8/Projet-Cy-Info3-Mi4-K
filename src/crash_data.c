#include "../include/crash_data.h"
#include "../include/bricabrac.h"

//Fonction qui retourne la valeur la plus petite des deux entiers entrés 
int min(int a, int b){ 
    return (a < b) ? a : b;
}

//Fonction qui retourne le plus grand entier des trois rentrés
int max3(int a, int b, int c){
    return max(a, max(b, c)); 
}

//Fonction qui retourne le plus petit entier des trois rentrés
int min3(int a, int b, int c){
    return min(a, min(b, c)); 
}

/*
        Fonction AVL
*/

/*
    Fonction qui initialise chaque noeud de l'AVL, il appelle toute les fonctions d'initialisation des listes Chainées de Vehicules et Victime.
    Elle retourne ensuite le noeud avec toute les valeurs correspondant à la clé de la collision
*/
AvlCollision* initialiserAVL(double id, int vehicule_id, int trajet, int type, int genre, int age, int gravite){
    AvlCollision* nouv = (AvlCollision*)malloc(sizeof(AvlCollision));
    if(nouv == NULL){
    printf("Erreur d'allocation memoire\n");
    exit(EXIT_FAILURE);
}
    nouv->id_collision = id;
    nouv->eq = 0;
    nouv->fg = NULL;
    nouv->fd = NULL;
    nouv->tete = initialiserVehicule(vehicule_id, trajet, type, genre, age, gravite);

    return nouv;
}

//Fonction de rotation Gauche qui retourne le noeud de pivot
AvlCollision* rotationGauche(AvlCollision* a){
    AvlCollision* pivot = a->fd;
    int eq_a = a->eq, eq_p = pivot->eq;

    a->fd = pivot->fg;
    pivot->fg = a;

    a->eq = eq_a - max(eq_p, 0) - 1;
    pivot->eq = min3(eq_a - 2, eq_a + eq_p - 2, eq_p -1);

    return pivot;
}

//Fonction de rotation Droite qui retourne le noeud de pivot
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

//Fonction rotation droite-gauche
AvlCollision* doubleGauche(AvlCollision* a){
    a->fd = rotationDroite(a->fd);
    return rotationGauche(a);
}

//Fonction rotation gauche-droite
AvlCollision* doubleDroite(AvlCollision* a){
    a->fg = rotationGauche(a->fg);
    return rotationDroite(a);
}

//Fonction d'équilibre de L'AVL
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

//Fonction d'insertion de chaque noeud dans l'AVL en fonction des noeuds existants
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

//Fonction de lecture de fichier CSV et créer l'AVL à paritir du début
AvlCollision* chargerAvl(AvlCollision* a, FILE* f, int* h){

    int year;
    int idcollision;
    double cle;

    int idvehicule;
    int trajet;
    int type;
    int genre;
    int naissance;
    int gravite;

    int tmp2;
    int age;
    int lecture;

    fscanf(f, "%*[^\n]\n");

    while((lecture = fscanf(f, "%4d;%8d;%d;%d;%d;%d;%d;%d;%d",
          &year, &idcollision, &idvehicule, &tmp2,
          &type, &gravite, &genre, &naissance, &trajet)) == 9){

        if(year < 2005 || year > 2024 ||
           idcollision < 0 || idcollision >= CALCUL_ID){

            printf("Erreur : annee ou identifiant invalide\n");
            exit(1);
        }
        // Construction d'une cle unique en combinant l'annee et l'identifiant
        cle = year * CALCUL_ID + idcollision;

        if(naissance <= 0 || naissance > year ||
           year - naissance > 130){
            
            // -1 indique un age inconnu ou incoherent, sans supprimer la victime
            // La valeur 0 reste un age valide            
            age = -1;
        }
        else{
            age = year - naissance;
        }

        a = insertionAVL(a, cle, h, idvehicule,
                         trajet, type, genre, age, gravite);
    }
    // Distingue la fin normale du fichier d'une erreur de lecture
    if(lecture != EOF || ferror(f)){
    printf("Erreur de lecture du fichier CSV\n");
    exit(1);
}

    return a;
}

//Fonction de calcul de la hauteur de l'AVL
int hauteurAvl(AvlCollision* a){
    if(a == NULL){
        return -1;
    }
    return 1 + max(hauteurAvl(a->fg), hauteurAvl(a->fd));
}

//Fonction de recherche dans l'AVL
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

//Fonction qui initialise la Liste Chainée de Vehilcules et qui appelle la foction pour créer celle des Victimes
ChainonVehicule* initialiserVehicule(int vehicule_id, int trajet, int type, int genre, int age, int gravite){
    ChainonVehicule* nouv = (ChainonVehicule*)malloc(sizeof(ChainonVehicule));
    if(nouv == NULL){
    printf("Erreur d'allocation memoire\n");
    exit(EXIT_FAILURE);
}
    nouv->vehicule_id = vehicule_id;
    nouv->trajet = trajet;
    nouv->suivant = NULL;
    nouv->tete = initialiserVictime(type, genre, age, gravite);

    return nouv;
}

// Fonction d'insertion des vehicules dans la liste chainée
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

//Fonction d'initialisation de la liste Chainée de Victimes
ChainonVictime* initialiserVictime(int type, int genre, int age, int gravite){
    ChainonVictime* nouv = (ChainonVictime*)malloc(sizeof(ChainonVictime));
    if(nouv == NULL){
    printf("Erreur d'allocation memoire\n");
    exit(EXIT_FAILURE);
}
    nouv->type = type;
    nouv->genre = genre;
    nouv->age = age;
    nouv->gravite = gravite;
    nouv->suivant = NULL;

    return nouv;
}

//Fonction d'insertion des Victimes dans une Pile
ChainonVictime* insertionVictime(ChainonVictime* tete, int type, int genre, int age, int gravite) {
    ChainonVictime* nouv = initialiserVictime(type, genre, age, gravite);
    nouv->suivant = tete;
    return nouv;
}

//Fonction de test pour afficher l'intégralité de l'AVL et des listes Chainées corr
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

//Fonction de liberation de toute la liste des victimes d'un véhicule
void libererVictimes(ChainonVictime* tete){
    ChainonVictime* tmp;
    while (tete != NULL) {
        tmp = tete->suivant; // On sauvegarde l'adresse du suivant avant de détruire
        free(tete);
        tete = tmp;
    }
}

//Fonction de liberation de toute la liste des véhicules d'un accident (et leurs victimes)
void libererVehicules(ChainonVehicule* tete){
    ChainonVehicule* tmp;
    while (tete != NULL) {
        tmp = tete->suivant;
        libererVictimes(tete->tete); // On libère d'abord les victimes de ce véhicule !
        free(tete);                  // Puis le véhicule lui-même
        tete = tmp;
    }
}

//Fonction de liberation de tout l'AVL (avec un parcours postfixe)
void libererAVL(AvlCollision* a){
    if (a != NULL) {
        libererAVL(a->fg);
        libererAVL(a->fd);
        libererVehicules(a->tete);
        free(a);
    }
}

//Fonction final d'affichage d'un noeud de l'AVL mit en paramètre
void afficherAccident(AvlCollision* a){

    if(a == NULL){
        printf("Aucun accident trouve\n");
        return;
    }

    ChainonVehicule* courant = a->tete;

    printf("\nID de Collision: %.0f\n", a->id_collision);

    while(courant != NULL){

        printf("\nVehicule ID: %d | Trajet: %d\n",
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

//Focntion de demande d'un entier compris entre min et max
int demanderEntierBorne(const char *message, int min, int max){

    int valeur;
    int c;
    while(1){
        printf("%s", message);
        // Limite la lecture a huit caracteres pour eviter les entiers trop grands
        if(scanf("%8d", &valeur) == 1){
            // Verifie que le nombre saisi n'est pas suivi d'autres caracteres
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
            // Retourne -1 en cas de fin de saisie ou d'erreur
            if(feof(stdin) || ferror(stdin)){
                return -1;
            }
            viderBuffer();
        }

        // Evite une boucle infinie en fin de saisie
        if(feof(stdin) || ferror(stdin)){
            return -1;
        }

        printf("Erreur : veuillez entrer un nombre entre %d et %d.\n",
               min, max);
    }
}


//Fonction du menu  
void menuCrashData(AvlCollision* a){

    int choix;
    int annee;
    int id;
    double cle;

    AvlCollision* resultat;
    do{
        printf("\n=== MENU CRASH_DATA ===\n");
        printf("1. Rechercher un accident\n");
        printf("0. Quitter\n");
        choix = demanderEntierBorne("Votre choix : ", 0, 1);
        if(choix == -1){
            return;
        }
        if(choix == 1){
            annee = demanderEntierBorne(
                "Annee de l'accident (2005-2024) : ",
                2005, 2024);
            if(annee == -1){
                return;
            }
            id = demanderEntierBorne(
                "Numero collision_id : ",
                0, 99999999);
            if(id == -1){
                return;
            }
            cle = annee * CALCUL_ID + id;
            resultat = rechercherAVL(a, cle);
            if(resultat == NULL){
                printf("Aucun accident trouve pour cette annee et cet identifiant.\n");
            }
            else{
                afficherAccident(resultat);
            }
            printf("Appuyez sur Entree pour revenir au menu\n");
            viderBuffer();
        }
    }while(choix != 0);
}

//Fonction principale de crash_data
int crashData(FILE * f){
    if(f == NULL){
        printf("Erreur d'ouverture du fichier\n");
        return 1;
    }

    int h = 0;
    AvlCollision* a = NULL;

    a = chargerAvl(a, f, &h);

    printf("Hauteur de l'AVL : %d\n", hauteurAvl(a));

    menuCrashData(a);

    libererAVL(a);

    return 0;
}

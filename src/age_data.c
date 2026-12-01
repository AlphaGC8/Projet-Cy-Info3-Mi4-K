#include "../include/age_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
   

PChainon creerChainon(int age){
     Chainon* nouv = malloc(sizeof(Chainon));
     
     if(nouv==NULL){
        exit(1);
     }
     nouv->age = age;
     nouv->suivant = NULL;
     
     for(int i=0; i<2; i++){
        for(int j=0; j<3; j++){
             nouv->nb[i][j]=0;
         }
     }
     
     return nouv;
}              

PChainon chargerChainon(PChainon tete, FILE * f){
      int annee;
      int role;
      int genre;
      int naissance;
      int tmp2;
      int n;
      char ligne[256];
      fgets(ligne, sizeof(ligne),f);
      while(fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d", &annee, &tmp2, &tmp2, &tmp2, &role, &tmp2, &genre, &naissance, &tmp2)==9){
            if((genre == 1 || genre == 2) && (role >=1 && role <= 3) && (naissance > 0 && naissance <= annee)){
                  int age = annee - naissance;
                  PChainon p = rechercherChainon(tete, age, &n);

                        if(n == 0){
                              PChainon nouv = creerChainon(age);
                              if(p == NULL){
                                    nouv->suivant = tete;
                                    tete = nouv;
                              }
                              else{
                                    nouv->suivant = p->suivant;
                                    p->suivant = nouv;
                              }
                              p = nouv;
                        }
                        p->nb[genre - 1][role - 1]++;
            }
      }
      return tete;
}

PChainon rechercherChainon(PChainon tete, int age, int* n){
      PChainon p = tete;
      *n = 0;

      if(tete == NULL || age < tete->age) return NULL;

      while(p != NULL){           
            if(p->age == age){
                  *n = 1;
                  return p;
            }

            if(p->suivant == NULL || p->suivant->age > age){
                  return p;
            }

            p = p->suivant;
      }
      return NULL;
}

float pourcentage(int partie, int total){
      if(total == 0){
            return 0;
      }   
      return ((float) partie / total)*100;
}

int effectif(PChainon p, int filtre1, int filtre2){
      int nb = 0;
      for(int i = 0; i<2;i++){
         for(int j =0; j<3;j++){
            if((i == filtre1 - 1 || filtre1 == 0) && (j == filtre2 -1 || filtre2 == 0)){
               nb += p->nb[i][j];
            }
         }
      }   
      return nb;
}

void afficherChainon(PChainon tete, int filtre1, int filtre2){
   PChainon p = tete;
   int total = 0;
   int nombre;
   float pourcent;
   //calcul de l'effectif total
   while( p != NULL){
         total += effectif(p, filtre1, filtre2);
           p = p->suivant;
   }
   if (total==0){
        printf("Aucune personne correspondante\n");
           return;
   }
   //retour au debut de la liste
    p = tete;
   //affichage des pourcentages
   while( p!= NULL){
        nombre = effectif(p, filtre1, filtre2);
        pourcent = pourcentage(nombre, total);
        printf("Pour %d an(s) : %.2f %%|", p->age, pourcent);
        for(int i= 0; i<(int)(pourcent * 10); i++){
           printf("#");
        }
      printf("\n");
      p = p->suivant;
   }  
      
}

//Repris du projet de Preing1
//
                break;

            case '3':

                printf("\n0 - Tous les genres\n");
                printf("1 - Hommes\n");
                printf("2 - Femmes\n");

                filtre1 = lire_touche() - '0';

                printf("\n0 - Tous les roles\n");
                printf("1 - Conducteurs\n");
                printf("2 - Passagers\n");
                printf("3 - Pietons\n");

                filtre2 = lire_touche() - '0';

                if(filtre1 >= 0 && filtre1 <= 2 &&
                   filtre2 >= 0 && filtre2 <= 3){

                    afficherChainon(tete, filtre1, filtre2);
                }
                else{
                    printf("Filtres invalides\n");
                }

                break;

            case '0':
                printf("Fin de AGE_DATA\n");
                break;

            default:
                printf("Choix invalide\n");
        }

    }while(choix != '0');
}

void libererListe(PChainon tete){

    PChainon p;

    while(tete != NULL){

        p = tete->suivant;

        free(tete);

        tete = p;
    }
}


main(int argc, char ** argv){
      FILE * f = fopen(argv[1], "r");
    return 0;
}
 --- LECTURE D'UNE TOUCHE AU MENU ---
// Utilise fgets (pas _getch) car ici on veut que l'utilisateur voie ce qu'il tape
static char lire_touche(void) {
    char buf[8];
    printf("\nEntrez votre choix : ");
    if (fgets(buf, sizeof(buf), stdin) == NULL) return '0';
    return buf[0];   // on ne garde que le premier caractère saisi
}

void menuAgeData(PChainon tete){

    char choix;
    int filtre1, filtre2;

    do{

        printf("\n===== AGE DATA =====\n");
        printf("1 - Statistiques par genre\n");
        printf("2 - Statistiques par role\n");
        printf("3 - Statistiques avec filtres\n");
        printf("0 - Quitter\n");

        choix = lire_touche();

        switch(choix){

            case '1':

                printf("\nHommes :\n");
                afficherChainon(tete, 1, 0);

                printf("\nFemmes :\n");
                afficherChainon(tete, 2, 0);

                break;

            case '2':

                printf("\nConducteurs :\n");
                afficherChainon(tete, 0, 1);

                printf("\nPassagers :\n");
                afficherChainon(tete, 0, 2);

                printf("\nPietons :\n");
                afficherChainon(tete, 0, 3);

                break;

            case '3':

                printf("\n0 - Tous les genres\n");
                printf("1 - Hommes\n");
                printf("2 - Femmes\n");

                filtre1 = lire_touche() - '0';

                printf("\n0 - Tous les roles\n");
                printf("1 - Conducteurs\n");
                printf("2 - Passagers\n");
                printf("3 - Pietons\n");

                filtre2 = lire_touche() - '0';

                if(filtre1 >= 0 && filtre1 <= 2 &&
                   filtre2 >= 0 && filtre2 <= 3){

                    afficherChainon(tete, filtre1, filtre2);
                }
                else{
                    printf("Filtres invalides\n");
                }

                break;

            case '0':
                printf("Fin de AGE_DATA\n");
                break;

            default:
                printf("Choix invalide\n");
        }

    }while(choix != '0');
}

void libererListe(PChainon tete){

    PChainon p;

    while(tete != NULL){

        p = tete->suivant;

        free(tete);

        tete = p;
    }
}

int ageData(char nomFichier[]){

    FILE* f = fopen(nomFichier, "r");

    if(f == NULL){
        printf("Erreur d'ouverture du fichier\n");
        return 1;
    }

    PChainon tete = NULL;

    tete = chargerChainon(tete, f);

    fclose(f);

    menuAgeData(tete);

    libererListe(tete);

    return 0;
}

main(int argc, char ** argv){
      FILE * f = fopen(argv[1], "r");
    return 0;
}

#include "../include/age_data.h"
#include "../include/bricabrac.h"

// Fonction qui cree un chainon pour un age donne et initialise ses effectifs a 0
PChainon creerChainon(int age){
     Chainon* nouv = malloc(sizeof(Chainon));
     
    if(nouv == NULL){
    printf("Erreur d'allocation memoire\n");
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

// Fonction qui lit le fichier CSV et construit la liste chainee triee par age
PChainon chargerChainon(PChainon tete, FILE* f){

    int annee;
    int role;
    int genre;
    int naissance;
    int tmp2;
    int n;
    int lecture;
    char ligne[256];

    // Ignorer la ligne des titres
    if(fgets(ligne, sizeof(ligne), f) == NULL){
        printf("Erreur : fichier vide ou illisible\n");
        exit(1);
    }

    while((lecture = fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d",
          &annee, &tmp2, &tmp2, &tmp2, &role,
          &tmp2, &genre, &naissance, &tmp2)) == 9){

        // Verification des donnees
        if((genre == 1 || genre == 2) &&
           (role >= 1 && role <= 3) &&
           (annee >= 2005 && annee <= 2024) &&
           (naissance > 0 && naissance <= annee) &&
           (annee - naissance <= 130)){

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
			// Les indices du tableau commencent a 0 contrairement aux valeurs du CSV
            p->nb[genre - 1][role - 1]++;
        }
    }

    if(lecture != EOF || ferror(f)){
        printf("Erreur de lecture du fichier CSV\n");
        exit(1);
    }

    return tete;
}

// Fonction qui recherche un age dans la liste chainee
// Si l'age n'existe pas, elle retourne le chainon precedent pour permettre son insertion
PChainon rechercherChainon(PChainon tete, int age, int* n){
	
      PChainon p = tete;
	
	// n indique si l'age recherche existe deja dans la liste
      *n = 0;

      if(tete == NULL || age < tete->age) return NULL;

      while(p != NULL){           
            if(p->age == age){
                  *n = 1;
                  return p;
            }

		    // Retourne la position d'insertion pour eviter un second parcours
            if(p->suivant == NULL || p->suivant->age > age){
                  return p;
            }

            p = p->suivant;
      }
      return NULL;
}

// Fonction qui calcule le pourcentage d'un effectif par rapport a l'effectif total
float pourcentage(int partie, int total){
      if(total == 0){
            return 0;
      }   
      return ((float) partie / total)*100;
}

// Fonction qui calcule l'effectif d'un chainon selon les filtres de genre et de role
int effectif(PChainon p, int filtre1, int filtre2){
      int nb = 0;
	  // Un filtre egal a 0 permet de selectionner toutes les categories
      for(int i = 0; i<2;i++){
         for(int j =0; j<3;j++){
            if((i == filtre1 - 1 || filtre1 == 0) && (j == filtre2 -1 || filtre2 == 0)){
               nb += p->nb[i][j];
            }
         }
      }   
      return nb;
}

// Fonction qui affiche la pyramide des ages par tranches selon les filtres selectionnes
void afficherChainon(PChainon tete, int filtre1, int filtre2, int ecart){
   PChainon p = tete;
   int total = 0;
   int m = 0;
   int nombre;
   int fin;
   float pourcent;

   if(ecart<=0){
      printf("Ecart invalide\n");
      return;
   }   
   //calcul de l'effectif total
   while(p != NULL){
         total += effectif(p, filtre1, filtre2);
           m = p->age;
           p = p->suivant;
   }
   if (total==0){
        printf("Aucune personne correspondante\n");
           return;
   }
     printf("Effectif total : %d\n", total);
   //retour au debut de la liste
    p = tete;
   //parcours des tranches d'age
   for(int debut = 0; debut<=m; debut += ecart){
        fin = debut + ecart - 1;
      if(fin > m){
         fin = m;
      }
      nombre = 0;
      while(p != NULL && p->age <= fin){
         nombre += effectif(p, filtre1, filtre2);
         p = p->suivant;
      }
      pourcent = pourcentage(nombre, total);
      printf("%3d - %3d ans : %6.2f %% ", debut, fin, pourcent);
	  // Permet de limiter l'affichage a 50 dieses avec un arrondi
      int barre = (int)(pourcent / 2 + 0.5);

	  // Affiche au moins un diese si l'effectif est non nul
      if(nombre > 0 && barre == 0){
          barre = 1;
      }

      for(int i = 0; i < barre; i++){
          printf("#");
      }
      
      printf("\n");
   }
}

// Reprise du sujet de Ping1
// Utilise fgets (pas _getch) car ici on veut que l'utilisateur voie ce qu'il tape
// Fonction qui recupere et verifie la saisie d'un caractere dans le menu
static char lire_touche(void){
    char buf[8];
    printf("\nEntrez votre choix : ");
    if(fgets(buf, sizeof(buf), stdin) == NULL){
        return '0';
    }
    if(strchr(buf, '\n') == NULL && !feof(stdin)){
        viderBuffer();
        return '?';
    }
    if(buf[0] == '\n' ||
       (buf[1] != '\n' && buf[1] != '\0')){
        return '?';
    }
    return buf[0];
}

// Fonction qui permet a l'utilisateur de choisir l'ecart d'age et les statistiques souhaitees
 void menuAgeData(PChainon tete){

    char choix;
    int filtre1, filtre2;
    int ecart;
    int c;

	 // Redemande un ecart d'age tant que la saisie est invalide
     do {
       printf("Entrez l'ecart d'age (1 a 200) : ");
       ecart = 0;
       if(scanf("%4d", &ecart) != 1){
         if(feof(stdin) || ferror(stdin)){
            return;
         }
        viderBuffer();
        }
        else{
            c = getchar();
            if(c ==  EOF){
                return;
            }
            if(c != '\n'){
                viderBuffer();
                ecart = 0;
            }
         }       
         if(ecart <=0 || ecart > 200){
             printf("Ecart invalide\n");
         }    
       
    } while (ecart<=0 || ecart>200);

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
                afficherChainon(tete, 1, 0, ecart);

                printf("\nFemmes :\n");
                afficherChainon(tete, 2, 0, ecart);

                break;

            case '2':

                printf("\nConducteurs :\n");
                afficherChainon(tete, 0, 1, ecart);

                printf("\nPassagers :\n");
                afficherChainon(tete, 0, 2, ecart);

                printf("\nPietons :\n");
                afficherChainon(tete, 0, 3, ecart);

                break;

            case '3':

		do { printf("\n0 - Tous les genres\n");
		        printf("1 - Hommes\n");
		        printf("2 - Femmes\n");

		        filtre1 = lire_touche() - '0';

		        // Verification de la fin de saisie
		        if(feof(stdin)){
		            return;
		        }
			
			if (filtre1 <0 || filtre1 >2) {
				printf("Genre invalide\n");
			}
		} while (filtre1 <0 || filtre1 >2);
		
		do {
		        printf("\n0 - Tous les roles\n");
		        printf("1 - Conducteurs\n");
		        printf("2 - Passagers\n");
		        printf("3 - Pietons\n");

		        filtre2 = lire_touche() - '0';

		        // Verification de la fin de saisie
		        if(feof(stdin)){
		            return;
		        }
		 	if (filtre2 < 0 || filtre2 >3) {
		 		printf("Role invalide\n");
		 	}
		 } while (filtre2<0 || filtre2 >3);
                afficherChainon(tete, filtre1, filtre2, ecart);
                
                break;

            case '0':
                printf("Fin de AGE_DATA\n");
                break;

            default:
                printf("Choix invalide\n");
        }
    }while(choix != '0');
}

// Fonction qui libere la memoire allouee a chaque chainon de la liste
void libererListe(PChainon tete){
    PChainon p;
    while(tete != NULL){
        p = tete->suivant;
        free(tete);
        tete = p;
    }
}

// Fonction principale de AGE_DATA qui charge les donnees, lance le menu et libere la liste
int ageData(FILE* f){
    if(f == NULL){
        printf("Erreur d'ouverture du fichier\n");
        return 1;
    }
    PChainon tete = NULL;
    tete = chargerChainon(tete, f);
    menuAgeData(tete);
    libererListe(tete);

    return 0;
}

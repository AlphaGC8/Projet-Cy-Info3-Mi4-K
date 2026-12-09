#include "../include/bibliotheque.h"

//Les fonctions qui sont utiles partout

//Fonction qui retoune le maximum des deux entiers entrés
int max(int a, int b){ 
    return (a > b) ? a : b;
}

//Fonction qui vide le tampon jusqu'à la fin de la ligne
void viderBuffer(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

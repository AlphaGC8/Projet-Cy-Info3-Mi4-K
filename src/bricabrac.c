#include "../include/bibliotheque.h"

//Les fonctions qui sont utiles partout

int max(int a, int b){ 
    return (a > b) ? a : b;
}

void viderBuffer(void){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

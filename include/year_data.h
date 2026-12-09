#include "../include/bibliotheque.h"

#define MAX_ANNEE 20

typedef struct annee{
	int nmbaccident;
	int indemne;
	int tue;
	int blessegrave;
	int blesseleger;
} Annee;

void initialiser_tableau(Annee tab[]);
void charger_tableau(Annee tab[], FILE *f);
int actionMenu(Annee tab[]);
void menu(Annee tab[]);
void afficherTableau(int year, Annee tab[]);
void vide_buffer();
int yearData(FILE * f);

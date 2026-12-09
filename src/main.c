#include "../include/main.h"

int main(int argc, char ** argv) {
	if (argc < 3) {
    		printf("Erreur, passez le fichier et le mode en argument\n");
	return 1;
	}
	
	// verifie qu'il y ait bien 2 element en plus de l'executable quand on execute 
	
	FILE * f = fopen(argv[2], "r");
	if (f == NULL) {
    		printf("Erreur, pas de fichier trouvé\n");
    		return 1;
	}
	
	// erreur si on trouve pas de fichier
	
	if (strcmp(argv[1], "YEAR_DATA") == 0) {
		yearData(f);
	}
	else if (strcmp(argv[1], "AGE_DATA") == 0) {
		ageData(f);
	}
	else if (strcmp(argv[1], "CRASH_DATA") == 0) {
		crashData(f);
	}
	
	// lance la fonction correspondante si le nom est bien écrit en exécutant
	
	else {
		printf("Erreur, saisissez ./crashTech YEAR_DATA/AGE_DATA/CRASH_DATA NomDuFichier\n");
		fclose(f);
		return 1;
	}
	
	// si aucun des programmes n'est lancé et que les autres erreurs ne se sont pas lances, erreur
	
	fclose(f);
	return 0;
}

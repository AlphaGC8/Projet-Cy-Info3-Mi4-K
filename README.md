# Projet-Cy-Info3-Mi4-K

Projet informatique du 3e semestre du cycle préparatoire de CY Tech.

Ce programme `crashTech` permet d'établir une analyse un fichier CSV d'accidents de la route (années 2005 à 2024) et propose trois modes d'analyse.

---

## Sommaire

1. [Structure du projet](#structure-du-projet)
2. [Compilation et exécution sous Windows](#compilation-et-exécution-sous-windows)
3. [Compilation et exécution sous Linux](#compilation-et-exécution-sous-linux)
4. [Utilisation](#utilisation)
5. [Nettoyage](#nettoyage)

---

## Structure du projet

```
Projet-Cy-Info3-Mi4-K/
├── Makefile
├── README.md
├── include/        # fichiers d'en-tête (.h)
├── src/            # fichiers sources (.c)
│   ├── main.c
│   ├── year_data.c
│   ├── age_data.c
│   ├── crash_data.c
│   └── bricabrac.c
└── data/
    ├── big/        # gros jeux de données
    └── small/      # petits jeux de données pour les tests
```

---
## Compilation et exécution sous Windows

Ouvrir un terminal (PowerShell ou Invite de commandes) **à la racine du projet**, puis :

```bat
mingw32-make
.\crashTech.exe CRASH_DATA data\big\cy_crash_tech_big_shuffled.csv
```

> Dans l'Invite de commandes (`cmd`), on peut écrire `crashTech.exe` ou `.\crashTech.exe`.
> Dans PowerShell, le `.\` est obligatoire.

Autres exemples :

```bat
.\crashTech.exe YEAR_DATA data\big\cy_crash_tech_big_shuffled.csv
.\crashTech.exe AGE_DATA  data\small\cy_crash_tech_small_sorted.csv
```

---

## Compilation et exécution sous Linux

Ouvrir un terminal **à la racine du projet**, puis :

```bash
make
./crashTech CRASH_DATA data/big/cy_crash_tech_big_shuffled.csv
```

Autres exemples :

```bash
./crashTech YEAR_DATA data/big/cy_crash_tech_big_shuffled.csv
./crashTech AGE_DATA  data/small/cy_crash_tech_small_sorted.csv
```

---

## Utilisation

Syntaxe générale :

```
crashTech <MODE> <fichier.csv>
```

Les deux arguments sont obligatoires, dans cet ordre. Le mode s'écrit **en majuscules**.

### Les trois modes

| Mode | Description |
|------|-------------|
| `YEAR_DATA`  | Statistiques pour une année donnée (2005 à 2024) : nombre d'accidents, personnes indemnes, tuées, blessées gravement, blessées légèrement. Le programme demande `o` / `n` pour savoir si l'on veut consulter une année. |
| `AGE_DATA`   | Répartition des personnes impliquées par tranche d'âge. Menu : statistiques par genre, par rôle (conducteur, passager, piéton), ou avec filtres et écart d'âge au choix (1 à 200). |
| `CRASH_DATA` | Recherche d'un accident précis à partir de son année (2005 à 2024) et de son numéro `collision_id`. Les données sont chargées dans un arbre AVL, dont la hauteur est affichée au démarrage. |

### Exemple avec `CRASH_DATA`

```
Hauteur de l'AVL : ...

=== MENU CRASH_DATA ===
1. Rechercher un accident
0. Quitter
Votre choix : 1
Annee de l'accident (2005-2024) : 2005
Numero collision_id : 1
```

### Messages d'erreur possibles

| Message | Cause |
|---------|-------|
| `Erreur, passez le fichier et le mode en argument` | Il manque un argument. |
| `Erreur, pas de fichier trouvé` | Le chemin du fichier CSV est incorrect. |
| `Erreur, saisissez ./crashTech YEAR_DATA/AGE_DATA/CRASH_DATA NomDuFichier` | Le nom du mode est mal écrit. |

---


## Nettoyage

Pour supprimer l'exécutable et les fichiers objets (`.o`) :

**Linux**

```bash
make clean
```

**Windows**

La cible `clean` du Makefile utilise la commande `rm`, absente de `cmd` et de PowerShell. Deux solutions :

```bat
:: Option 1 : depuis Git Bash ou MSYS2
mingw32-make clean

:: Option 2 : depuis cmd
del /Q *.o crashTech.exe
```

---

## Erreurs fréquentes

| Problème | Solution |
|----------|----------|
| `mingw32-make n'est pas reconnu` | Ajouter le dossier `bin` de MinGW au `PATH` Windows, puis rouvrir le terminal. |
| `'crashTech.exe' n'est pas reconnu` (PowerShell) | Écrire `.\crashTech.exe` avec le `.\` devant. |
| `Erreur, pas de fichier trouvé` | Vérifier le chemin : `\` sous Windows, `/` sous Linux, et lancer la commande depuis la racine du projet. |
| `./crashTech: Permission denied` (Linux) | `chmod +x crashTech` |
| `make: gcc: command not found` | Installer `build-essential` (voir Prérequis). |

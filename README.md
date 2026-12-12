# Projet-Cy-Info3-Mi4-K

Projet informatique du 3e semestre du cycle préparatoire de CY Tech.

Ce programme `crashTech` permet d'établir une analyse un fichier CSV d'accidents de la route (années 2005 à 2024) et propose trois modes d'analyse.

## Structure du projet

```
Projet-Cy-Info3-Mi4-K/
├── Makefile
├── README.md
├── include/        # fichiers d'en-tête(.h)

└── src/            # fichiers sources (.c)
    ├── main.c
    ├── year_data.c
    ├── age_data.c
    ├── crash_data.c
    └── bricabrac.c
́
```
Hello desole pour la reponse tardive
Honnetement je me sens con d’avoir fais ça jeudi
Je n’avais pas refléchie sur les repercutions que ca aller engendrer.
J’y ai reflechi toute la journée et je regrette amerment d’avoir envoyer le message
Je m’excuse vraiment pour se que ca t’as fais
Est ce que tu me laisses une seconde chance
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
.\crashTech.exe YEAR_DATA cy_crash_tech_big_shuffled.csv
.\crashTech.exe AGE_DATA  cy_crash_tech_small_sorted.csv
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

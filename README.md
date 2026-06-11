# Projet multidisciplinaire : Couverture médicale de la France métropolitaine hors Corse

## Présentation du projet

Ce projet s'appuie sur un algorithme génétique pour proposer une répartition optimale de l'implantation des hôpitaux en France métropolitaine hors Corse.

L'objectif est de minimiser le nombre d'habitants en désert médical (communes sans hôpital et hôpital voisin dans un rayon de 10km) tout en équilibrant le nombre d'hôpitaux et de CHRU (Centres Hospitaliers Régionaux Universitaires).

Le projet permet de visualiser l'évolution de l'algorithme génétique via une interface graphique avec les données clés, et de générer un rapport PDF détaillé par département.


## Préréquis
- Nécessite la librairie MLV pour l'affichage de l'interface graphique
> Se référer à [ce lien](http://www-igm.univ-mlv.fr/~boussica/mlv/api/English/html/download.html) pour installer la librairie MLV
- Un environnement de travail permettant la compilation et l'exécution de code en C (compilateur gcc recommandé)
- Python3 installé sur l'environnement de travail afin de générer le rappport PDF
> Se référer à [ce lien](https://www.python.org/downloads/) pour l'installation de Python


## Structure du projet
Le projet est structuré comme suit:

```
Projet_multi/
├── makefile                    # Compilation et exécution du programme C
└── src/                        
    ├── main.c                
    ├── genetique.c             # Algorithme génétique                
    ├── genetique.h              
    ├── interface.c             # Affichage graphique avec libMLV
    ├── interface.h    
    ├── parsing.c               # Parser CSV des 2 fichiers générés à partir de preparsing.c
    └── parsing.h
└── precalcul-src/
    ├── main.c
    ├── preparsing.c            # Parser CSV INSEE (communes...2025.csv) et calcul des voisins pour stocker dans 2 fichiers cities.csv et neighborhoods.csv
    ├── preparsing.h
    └── makefile
└── pdf-src/
    ├── generate_pdfs.py        # Générateur de PDF en Python
    └── requirements.txt        # Dépendances Python
└── output/ 
    ├── output.pdf              # Rapport PDF
    ├── output.csv              # Résultats de l'algorithme
    └── output_map.png          # Capture du rendu graphique
└── data/ 
    ├── communes-france-metropole-2025.csv      # Données INSEE de base
    ├── cities.csv                              # csv extrait contenant seulement le nombre de population, la latitude et la longitude
    ├── neighborhoods.csv                       # csv généré contenant la liste des voisins de chaque commune à 10km
    ├── departements.geojson                    # contours des départements, utilisé dans le rendu PDF
    └── ...
```

## Exécution
- Ouvrir un terminal
- Copier le dépot du projet :
    - `git clone https://git.disroot.org/SimonSayeBabu/Projet_multi.git`
- Se placer dans le répertoire du projet :
    - `cd Projet_multi`
- Compiler et exécuter le projet :
    - `make start`
- Faire un nouvel environnement virtuel Python, pour éviter d'installer des modules sur l'installation principale
    - Windows (terminal batch, pas powershell): `rd /s /q "pdf-src/.venv" & python -m venv pdf-src/.venv && call pdf-src\.venv\Scripts\activate && pip install -r pdf-src/requirements.txt && deactivate`
    - Linux: `rm -r pdf-src/.venv/ ; python3 -m venv pdf-src/.venv && . ./pdf-src/.venv/bin/activate && pip install -r pdf-src/requirements.txt && deactivate`
- Exécuter le script Python pour générer le PDF à travers l'environnement virtuel
    - Windows: `call pdf-src\.venv\Scripts\activate && python pdf-src/generate_pdfs.py && deactivate`
    - Linux: `. ./pdf-src/.venv/bin/activate && python3 pdf-src/generate_pdfs.py && deactivate`
- Les résultats de l'algorithme ainsi que le rapport PDF se retrouvent dans le répertoire `/output`

## Documentation

### Génétique

Utilise un algorithme génétique pour trouver la meilleure solution.

L'algorithme utilisé est le suivant : `Habitants en France - Population en désert médical - (5000 * Nombre hôpitaux) + (4000 * Nombre CHRU)`. Ainsi, un hôpital retire 5000 points dans l'algorithme, et un CHRU lui en retire seulement 1000. Le nombre de points sera appelé **fitness**.

1. Initialisation: **Génération aléatoire** (population de **200 individus** générés quasi aléatoirement : par défaut, toutes les villes n'ont pas d'hopital, puis **10% de mutations aléatoires** (ajout/retrait d'hopital)).
2. Itération
    - I. Les **20% meilleurs individus** sont **"protégés"**
    - II. Tous les individus non protégés (excepté les 2 pires individus) sont écrasés par une **reproduction** utilisant le **croisement en deux points** entre **deux parents aléatoires obtenus via un tournoi** (obtenus en récupérant 3 individus, et en gardant le meilleur, à 2 reprises).
    - III. Les **2 pires individus** deviennent **quasi aléatoires** (comme à l'initialisation, 0 hopitaux, puis 10% mutations aléatoires)
    - IV. Tous les individus non protégés subissent des mutations : **0.0037%** de villes mutées (ajout/retrait), ce qui équivaut tout simplement à 1 seule ville.
    - V. Pour chaque individu : calcul de la population en désert médical puis calcul du fitness
    - VI. Tri des individus par **fitness décroissante**
    - VII. Recalcul des stats de l'individu TOP, partagés avec le programme principal (`main`)
    - VIII. `main`: mise à jour de l'interface avec les infos de l'invidivu TOP
3. Fin: au bout de **30000 itérations**. L'individu retenu est l'individu TOP de la 30000ème génération. L'individu faisant parti des protégés, il sera toujours celui avec la fitness la plus élevé.

**Croisement en deux points (two point crossover) :** Deux points de coupure sont sélectionnés aléatoirement. L'enfant reçoit le début du parent A, le milieu du parent B, et la fin du parent A.

### Interface

Affiche l'évolution de l'algorithme en temps réel via une interface graphique utilisant la librairie MLV.

Rendu graphique:
- Carte de la France: les points gris représentes les communes, les cercles bleus hôpitaux et les cercles rouges les CHRU
- Statistiques sur le panel droit: le nombre d'hôpitaux et de CHRU, le nombre de population et de communes en désert médical, la génération courante, la fitness, la taille de population ainsi que la fitness moyenne

### Parsing

Lit les données de villes et de voisinages à partir de fichiers CSV. Les données sont stockées dans des structures `City` qui contiennent la population, les coordonnées géographiques, la population du voisinage, et la liste des voisins.

### PDF Generator

Génère un rapport PDF détaillé par département via Python (ReportLab).

Contenu du PDF:
- Page de couverture: rendu de l'algorithme, statistiques gloables
- Une page sur la répartition des hôpitaux en France métropolitaine hors Corse + tableau récapitulatif par département (classement par % d'habitants en désert)
- Une page par département : Données clés, carte d'implantation des hôpitaux du département, tableau des hôpitaux et CHRUs, liste des communes en désert médical
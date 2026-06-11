# Projet multidisciplinaire : Couverture médicale de la France métropolitaine hors Corse

## Présentation du projet

Ce projet s'appuie sur un algorithme génétique pour proposer une répartition optimale de l'implantation des hôpitaux en France métropolitaine hors Corse.

L'objectif est de minimiser le nombre d'habitants en désert médical (communes sans hôpital et hôpital voisin dans un rayon de 10km )tout en équilibrant le nombre d'hôpitaux et de CHRU (Centres Hospitaliers Régionaux Universitaires).

Le projet permet de visualiser l'évolution de l'algorithme génétique via une interface graphique avec les données clés, et de générer un rapport PDF détaillé par département.


## Préréquis
- Nécessite la Librairie MLV pour l'affichage de l'interface graphique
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
    ├── interface.c             # Affichage graphique avec liBMLV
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
- Copier le depot du projet :
    - `git clone https://git.disroot.org/SimonSayeBabu/Projet_multi.git`
- Se placer dans le répertoire du projet :
    - `cd Projet_multi`
- Compiler et éxécuter le projet :
    - `make start`
- Faire un nouvel environnement virtuel Python, pour éviter d'installer des modules sur l'installation principale
    - Windows (terminal batch, pas powershell): `rd /s /q "pdf-src/.venv" & python -m venv pdf-src/.venv && call pdf-src\.venv\Scripts\activate && pip install -r pdf-src/requirements.txt && deactivate`
    - Linux: `rm -r pdf-src/.venv/ ; python3 -m venv pdf-src/.venv && . ./pdf-src/.venv/bin/activate && pip install -r pdf-src/requirements.txt && deactivate`
- Executer le script Python pour générer le PDF à travers l'environnement virtuel
    - Windows: `call pdf-src\.venv\Scripts\activate && python pdf-src/generate_pdfs.py && deactivate`
    - Linux: `. ./pdf-src/.venv/bin/activate && python3 pdf-src/generate_pdfs.py && deactivate`
- Les résultats de l'algorithme ainsi que le rapport PDF se retrouvent dans le répertoire /output

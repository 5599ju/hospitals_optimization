# Projet multidisciplinaire

## Présentation

Ce projet s'appuie sur un algorithme génétique pour proposer une répartition optimale de l'implantation des hopitaux en France métropolitaine hors Corse.

TODO

## Prerequis
- Necessite la Librairie MLV
> Se referrer à [ce lien](http://www-igm.univ-mlv.fr/~boussica/mlv/api/English/html/download.html)
- Un environnement de travail permettant la compilation et l'exécution de code en C
- Python installé sur l'environnement de travail
> Se referrer à [ce lien](https://www.python.org/downloads/)

## Exécution

- Ouvrir un terminal
- Copier le depot du projet :
    - `git clone https://git.disroot.org/SimonSayeBabu/Projet_multi.git`
- Se placer dans le répertoire du projet :
    - `cd Projet_multi`
- Compiler et executer le projet :
    - `make start`
- Faire un nouvel environnement virtuel Python, pour éviter d'installer des modules sur l'installation principale
    - Windows (terminal batch, pas powershell): `rd /s /q "pdf-src/.venv" & python -m venv pdf-src/.venv && call pdf-src\.venv\Scripts\activate && pip install -r pdf-src/requirements.txt && deactivate`
    - Linux: `rm -r pdf-src/.venv/ ; python3 -m venv pdf-src/.venv && . ./pdf-src/.venv/bin/activate && pip install -r pdf-src/requirements.txt && deactivate`
- Executer le script Python pour générer les PDFs (rapports détaillés), à travers l'environnement virtuel
    - Windows: `call pdf-src\.venv\Scripts\activate && python pdf-src/generate_pdfs.py && deactivate`
    - Linux: `. ./pdf-src/.venv/bin/activate && python3 pdf-src/generate_pdfs.py && deactivate`
- Accéder aux PDFs dans le répertoire `/output`

## Documentation

### `genetique.h`
TODO

### `interface.h`
TODO

### `parsing.h`

Fournit les structures de données et les fonctions de lecture des fichiers CSV décrivant les villes et leurs voisinages.

#### Structures

- **`Coords`** — coordonnées géographiques (`lat`, `lon`).
- **`City`** — ville avec sa population, ses coordonnées, la population cumulée de son voisinage, et la liste de ses voisins (`neighbors`, `nb_neighbors`).

#### Fonctions

**`parse_cities_csv`**

Lit un fichier CSV et remplit le tableau `cities` avec la population et les coordonnées (latitude, longitude) de chaque ville. Écrit le nombre de villes lues dans `*num_cities`. Format attendu par ligne : `population,latitude,longitude`.

**`parse_neighborhoods_csv`**

Lit un fichier CSV de voisinage et complète le tableau `cities` (déjà chargé par `parse_cities_csv`) avec la population du voisinage et la liste des identifiants de voisins de chaque ville. Alloue dynamiquement le tableau `neighbors` de chaque ville — à libérer par l'appelant. Format attendu par ligne : `population_voisinage,id_voisin1,id_voisin2,...`.

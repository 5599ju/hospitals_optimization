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

Implémente l'algorithme génétique pour optimiser la répartition des hôpitaux en France.

#### Structures

- **`Individual`** — Un individu d'une génération, identifié par un tableau de `uint8_t` où chaque bit représente la présence ou non d'un hôpital.
- **`Generation`** — Une génération de l'algorithme génétique contenant une population d'individus.
- **`TopIndividualStats`** — Les statistiques du meilleur individu : pointeur vers l'individu, nombre d'hôpitaux, nombre de C.H.R.U., population en désert hospitalier et nombre de villes en désert hospitalier.
- **`ReproduceMethod`** — Énumération des méthodes de reproduction : `CROSSOVER`, `ONEPOINT`, `TWOPOINT`.

#### Fonctions

**`initialize_generation`**

Initialise la première génération en la remplissant d'individus aléatoires et calcule leur fitness.

**`calculate_fitness`**

Calcule la fitness d'un individu en fonction des villes et leur population. Retourne la valeur de fitness. Optionnellement, affecte les nombres d'hôpitaux et de C.H.R.U. si les pointeurs sont fournis.

**`update_fitness`**

Calcule la fitness d'un individu et la définit dans sa valeur de fitness.

**`calculate_desert_population`**

Calcule le nombre d'habitants en désert hospitalier pour un individu donné. Une ville est en désert si elle n'a pas d'hôpital et aucun de ses voisins n'en a. Retourne la population totale de ces villes. Optionnellement, affecte le nombre de villes en désert si le pointeur est fourni.

**`get_average_fitness`**

Calcule et retourne la fitness moyenne d'une génération.

**`is_hospital`**

Vérifie si un hôpital ou C.H.R.U. est présent à l'index de ville donné. Retourne 1 si présent, 0 sinon.

**`is_chru_by_population`**

Détermine si une ville accueillerait un C.H.R.U. ou un simple hôpital selon sa population. Retourne 0 pour un hôpital, 1 pour un C.H.R.U.

**`random_individual`**

Crée un nouvel individu aléatoire.

**`reproduce`**

Crée un nouvel individu basé sur deux parents en utilisant la méthode spécifiée.

**`random_generation`**

Crée une génération remplie d'individus aléatoires. Utilisée pour la génération 0.

**`sort_individuals`**

Trie les individus d'une génération par fitness en ordre décroissant.

**`mutate`**

Mute un individu en inversant aléatoirement des bits dans son tableau d'hôpitaux.

**`next_generation`**

Crée la génération suivante basée sur les individus de la génération donnée et met à jour les statistiques du meilleur individu.

**`crossover_child`**

Calcule un enfant aléatoire entre deux individus en utilisant la méthode crossover : chaque hôpital de l'enfant a 50% de chances de copier la valeur de A ou B.

**`onepoint_child`**

Calcule un enfant aléatoire entre deux individus en utilisant la méthode onepoint : les hôpitaux sont aléatoirement divisés en deux entre A et B.

**`twopoint_child`**

Calcule un enfant aléatoire entre deux individus en utilisant la méthode twopoint : les hôpitaux sont aléatoirement divisés en trois entre A et B.

**`reverse_bit`**

Inverse le bit à l'index spécifié. Retourne la valeur avec le bit inversé.

**`try_improving_individual`**

Tente d'améliorer un individu en essayant d'inverser un bit d'hôpital aléatoire et en gardant le changement s'il améliore la fitness. Répète cette opération le nombre de fois spécifié.

**`select_parent_index`**

Sélectionne un index de parent en utilisant la sélection par tournoi. Sélectionne `TOURNAMENT_SIZE` individus aléatoires et retourne l'index du meilleur.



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

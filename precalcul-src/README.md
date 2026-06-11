# precalcul-src

Scripts de pré-calcul exécutés **une seule fois** pour transformer le CSV source brut en fichiers CSV optimisés utilisés par le programme principal.

## Exécution

- Ouvrir un terminal
- Se placer dans le répertoire `precalcul-src` du projet :
    - `cd precalcul-src`
- Compiler avec le Makefile :
  - `make`
- Exécuter le programme :
  - `./preparsing`
- Les fichiers `cities.csv` et `neighborhoods.csv` seront générés dans le même répertoire, prêts à être utilisés par le programme principal.
- Pour nettoyer les fichiers générés :
  - `make clean`

## Documentation

### `preparsing.h`

Fournit les structures et fonctions nécessaires à la lecture du CSV source, à l'écriture du CSV des villes et à la génération du CSV de voisinage.

#### Structures

- **`Coords`** — coordonnées géographiques (`lat`, `lon`).
- **`City`** — ville avec sa population et ses coordonnées.

#### Fonctions

**`parse_cities`**

Lit le CSV source brut (avec en-tête) et remplit le tableau `cities`. Extrait la population (colonne 7), la latitude (colonne 8) et la longitude (colonne 9). Attend exactement `MAX_CITIES` (34437) entrées.

**`write_city_csv`**

Écrit le tableau `cities` dans un fichier CSV simplifié, une ville par ligne au format `population,latitude,longitude`. C'est le fichier ensuite lu par `parse_cities_csv` dans le programme principal.

**`create_neighborhood_csv`**

Pour chaque ville, calcule la liste de ses voisines dans un rayon de 10 km (formule de Haversine) et écrit une ligne au format `population_cumulee,id_voisin1,id_voisin2,...`. C'est le fichier ensuite lu par `parse_neighborhoods_csv` dans le programme principal.

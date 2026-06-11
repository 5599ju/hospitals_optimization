# Parsing

Fournit les structures de données et les fonctions de lecture des fichiers CSV décrivant les villes et leurs voisinages.

## Structures

- **`Coords`** — coordonnées géographiques (`lat`, `lon`).
- **`City`** — ville avec sa population, ses coordonnées, la population cumulée de son voisinage, et la liste de ses voisins (`neighbors`, `nb_neighbors`).

## Fonctions

**`parse_cities_csv`**

Lit un fichier CSV et remplit le tableau `cities` avec la population et les coordonnées (latitude, longitude) de chaque ville. Écrit le nombre de villes lues dans `*num_cities`. Format attendu par ligne : `population,latitude,longitude`.

**`parse_neighborhoods_csv`**

Lit un fichier CSV de voisinage et complète le tableau `cities` (déjà chargé par `parse_cities_csv`) avec la population du voisinage et la liste des identifiants de voisins de chaque ville. Alloue dynamiquement le tableau `neighbors` de chaque ville — à libérer par l'appelant. Format attendu par ligne : `population_voisinage,id_voisin1,id_voisin2,...`.

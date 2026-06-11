# Genetique

Implémente l'algorithme génétique pour optimiser la répartition des hôpitaux en France.

## Structures

- **`Individual`** — Un individu d'une génération, identifié par un tableau de `uint8_t` où chaque bit représente la présence ou non d'un hôpital.
- **`Generation`** — Une génération de l'algorithme génétique contenant une population d'individus.
- **`TopIndividualStats`** — Les statistiques du meilleur individu : pointeur vers l'individu, nombre d'hôpitaux, nombre de C.H.R.U., population en désert hospitalier et nombre de villes en désert hospitalier.
- **`ReproduceMethod`** — Énumération des méthodes de reproduction : `CROSSOVER`, `ONEPOINT`, `TWOPOINT`.

## Fonctions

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



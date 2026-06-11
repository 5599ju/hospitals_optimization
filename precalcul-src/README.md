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

Parse le CSV source brut, génère les fichiers CSV optimisés pour les villes et les voisinages utilisés par le programme principal.

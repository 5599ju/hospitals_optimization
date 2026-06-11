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

1. Initialisation: Génération aléatoire (population de 50 individus générés quasi aléatoirement : par défaut, toutes les villes n'ont pas d'hopital, puis 10% de mutations aléatoires (ajout/retrait d'hopital)).
2. Itération
    - I. Les 20% meilleurs individus sont "protégés"
    - II. Tous les individus non protégés (excepté les 2 pires individus) sont écrasés par une reproduction TWO POINT entre deux parents aléatoires (obtenus en récupérant 3 individus, et en gardant le meilleur, à 2 reprises).
    - III. Les 2 pires individus deviennent quasi aléatoires (comme à l'initialisation, 0 hopitaux, puis 10% mutations aléatoires)
    - IV. Tous les individus non protégés subissent des mutations : 0.03% de bits mutés (ajout/retrait)
    - V. Pour chaque individu : calcul de la population en désert médical puis calcul du fitness
    - VI. Tri des individus par fitness décroissante
    - VII. Recalcul des stats de l'individu TOP (oui, c'est fait en double du coup, pas très grave), partagés avec main
    - VIII. Main: mise à jour de l'interface avec les infos de l'invidivu TOP
3. Fin: au bout de 10000 itérations. L'individu retenu est l'individu TOP de la 10000ème génération. (qui devrait aussi être le all time high vu qu'il est protégé)

### `interface.h`
TODO

### `parsing.h`

Lit les données de villes et de voisinages à partir de fichiers CSV. Les données sont stockées dans des structures `City` qui contiennent la population, les coordonnées géographiques, la population du voisinage, et la liste des voisins.
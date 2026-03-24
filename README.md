# Projet_multi

## Présentation

TODO

## Prerequis
- Necessite la Librairie MLV
> Ce referrer à [ce lien](http://www-igm.univ-mlv.fr/~boussica/mlv/api/English/html/download.html)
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
    - Windows: `rd /s /q & python -m venv pdf-src/.venv && call pdf-src\.venv\Scripts\activate && pip install -r pdf-src/requirements.txt`
        - TODO: Vérifier et s'assûrer que c'est bien la bonne commande.
    - Linux: `rm -r pdf-src/.venv/ ; python3 -m venv pdf-src/.venv && . ./pdf-src/.venv/bin/activate && pip install -r pdf-src/requirements.txt && deactivate`
- Executer le script Python pour générer les PDFs (rapports détaillés), à travers l'environnement virtuel
    - Windows: `call pdf-src\.venv\Scripts\activate && python pdf-src/generate_pdfs.py && deactivate`
        - TODO: Vérifier et s'assûrer que c'est bien la bonne commande.
    - Linux: `. ./pdf-src/.venv/bin/activate && python3 pdf-src/generate_pdfs.py && deactivate`
- Accéder aux PDFs dans le répertoire `/output`

## Documentation

### `genetique.h`
TODO

### `interface.h`
TODO

### `parsing.h`
TODO
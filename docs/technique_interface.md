# Interface
Affiche l'évolution de l'algorithme via MLV.

## Constantes définies
```
WINDOW_WIDTH = 70% de la largeur écran
WINDOW_HEIGHT = 80% de la hauteur écran

PANEL_LENGTH = 30% de WINDOW_WIDTH (panneau droit)

MIN_LAT = 42.356, MAX_LAT = 51.073
MIN_LON = -5.085, MAX_LON = 8.186

RADIUS_CITY = 1, RADIUS_HOSPITAL = 5, RADIUS_CHRU = 10
```


## Structures
**`CityHospitalState`** — État d'une ville :

- `NOTHING` : pas d'hôpital
- `HOSPITAL` : implantation d'un hôpital
- `CHRU` : implantation d'un CHRU (qui est aussi un hôpital)

## Fonctions

**`convert_x`**  
Convertit longitude → pixel X (normalisation).

**`convert_y`**  
Convertit latitude → pixel Y (normalisation, inversée car Y écran va vers le bas).

**`create_window`**  
Crée la fenêtre MLV, charge la font "D-DIN.ttf".

**`clear_window`**  
Efface la fenêtre, redessine le panneau droit blanc.

**`draw_city`**  
Dessine un point gris pour une commune.

**`draw_all_cities`**  
Dessine toutes les communes en appelant draw_city.

**`draw_hospital`**  
Dessine un cercle bleu de rayon pour un hôpital.

**`draw_chru`**  
Dessine un cercle rouge pour un CHRU.

**`draw_all_hospitals`**  
Dessine tous les hôpitaux et CHRU selon leur état.

**`description`**  
Affiche le panneau de droite avec :
- Nombre d'hôpitaux / CHRU
- Population en désert (%)
- Communes en désert (%)
- Génération
- fitness
- taille population
- fitness moyenne

**`render`**  
Le rendu principal, appelle `clear_window`, `draw_all_cities`, `draw_all_hospitals`, `description`.

**`wait_mouse`**  
Attend un clic souris.

**`close_window`**  
Libère la font et ferme la fenêtre.
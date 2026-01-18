# Mini-projet n°3 : Fractales et Récursivité (Sierpinski)

## Structure du projet :

`main.c` fichier principal contenant le menu interactif et la boucle d'exécution.
`utils.c` fichier contenant la définition de toutes les fonctions de tracé et de gestion mémoire.
`utils.h` fichier contenant la déclaration des structures et des fonctions du projet.

`/images` dossier de sortie contenant les fichiers image générés (.ppm).

---
## Le format PPM et Structure de données

Le format est géré par deux structures principales définie dans `utils.h` :

**Struct `picture`** :
Elle contient les dimensions de l'image (`width`, `height`) et un pointeur vers un tableau de pixels.

**Struct `color`** :
Elle définit les composantes Rouge, Verte et Bleue (RGB) d'un pixel.

## Gestion de la mémoire et des fichiers
La création et la sauvegarde des images reposent sur 3 fonctions fondamentales.

```c
picture new_pic(int width, int height);
```
*Cette fonction permet d'initialiser les données de l'image et d'allouer dynamiquement la mémoire nécessaire pour l'intégralité des pixels (tableau linéaire de taille width * height).*

```c
void set_pixel(picture *p, unsigned int x, unsigned int y, color *COLOR);
```
*Cette fonction gère l'attribution de la couleur à un pixel spécifique. Elle vérifie d'abord si les coordonnées (x, y) sont bien dans les limites de l'image, puis calcule l'index dans le tableau 1D via la formule index = (y * width) + x.*

```c
void save_picture(picture *p, char filePath[30]);
```
*Cette fonction gère la génération du fichier final. Elle écrit l'en-tête du format PPM (P6, dimensions, valeur max 255) puis écrit les données brutes des pixels (R, G, B) dans le fichier binaire.*

## Primitives de tracé (Lignes et Triangles)

```c
void draw_line(picture *p, unsigned int x1, unsigned int y1, unsigned int x2, unsigned int y2, color *COLOR);
```
*Cette fonction trace un segment entre deux points. Elle calcule le nombre d'étapes nécessaires ``n`` (basé sur la plus grande distance entre dx et dy), puis utilise une interpolation linéaire pour calculer les coordonnées de chaque pixel composant la ligne.*

```c
void sierpinski(picture *p, double x, double y, double size, color *COLOR);
```
*Cette fonction trace un triangle équilatéral simple. Elle prend un sommet de référence et une taille, calcule mathématiquement la position des deux autres sommets, et relie les points à l'aide de ``draw_line``.*

## Création d’images complexes (Récursivité)

#### Le Triangle de Sierpinski

```c
void sierpinski_triangle(picture *p, double x, double y, double size, color *COLOR);
```
*Cette fonction génère la fractale complète. Le principe est le suivant :*

- Condition d'arrêt : Si la taille est inférieure à 10 pixels, la récursivité s'arrête.

- Logique récursive : La fonction s'appelle elle-même 3 fois pour créer trois sous-triangles plus petits (taille / 2) positionnés aux sommets du triangle parent.

- Esthétique : À chaque niveau de profondeur, la couleur est légèrement assombrie (multiplication par 0.8) pour donner un effet de profondeur visuelle.

#### Le Tapis de Sierpinski (Carrés)
Pour aller plus loin, une variante géométrique a été implémentée.

```c
void sierpinski_square(picture *p, double x, double y, double size, color *COLOR);
```

*Cette fonction applique la même logique récursive que pour les triangles, mais sur des carrés. Elle divise la forme en 4 sous-carrés positionnés aux coins. Cela permet de vérifier que les règles de récursivité fonctionnent indépendamment de la forme géométrique tracée.*
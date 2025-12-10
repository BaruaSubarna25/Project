---
jupytext:
  text_representation:
    extension: .md
    format_name: myst
    format_version: 0.13
kernelspec:
  display_name: Python 3 (ipykernel)
  language: python
  name: python3
---

# Rapport de projet Image

*Les paragraphes en italique comme celui-ci vous donnent des
indications sur le contenu attendu; ils sont à supprimer une fois
votre rapport rédigé*

*Ce rapport pourra servir de support pour votre présentation orale*

*Soyez objectifs et factuels! Vous ne serez pas évalué sur ce que vous
affirmez, mais sur la pertinence et la justesse de ce que vous
affirmez.*

+++

## Auteurs

- Nom : BARUA, prénom : Subarna, courriel : subarna.barua@universite-paris-saclay.fr, groupe : MI4
- Nom : YIN, prénom : Haoran, courriel : haoran.yin@universite-paris-saclay.fr, groupe : MI4

+++

## Résumé du travail effectué

*Pour chaque partie du sujet, décrire brièvement l'avancement de votre
projet. Exemples de réponses: «non traitée», «réalisée, documentée,
testée», «réalisée, sauf 2.3», «réalisée mais non testée», «réalisée
sauf 2.4 pour lequel notre programme ne compile pas». Pour les
questions «Aller plus loin» plus ouvertes, décrire plus en détail ce
que vous avez choisi de réaliser.*

*En plus du rapport, la documentation de chaque fonction dans le code
devra préciser son auteur et votre degré de confiance dans
l'implantation et les éléments factuels motivant cette confiance:
présence de tests, bogues et limitations connus, etc.*

- Partie 1: Réalisée, documentée, testée
- Partie 2: Réalisée, documentée, testée
- Partie 3: Réalisée, documentée, testée
- Partie 4: Réalisée, documentée, testée
- Partie 5: Réalisée, documentée, testée
- Partie 6: Réalisée, documentée, testée

+++

## Démonstration

*Soutenez ce que vous affirmez dans la section précédente au moyen de
quelques exemples **bien choisis**. Vous pourrez par exemple compiler et
lancer certains de vos programmes, lancer des tests, afficher des images.*

*Ci-dessous, nous vous proposons un début de démonstration pour les différentes
parties*

*Ne gardez que des exemples pertinents qui mettent en valeur votre
travail. Inutile de perdre du temps sur le premier programme si vous
avez fait les suivants plus compliqués; l'auditeur se doutera bien que
vous avez réussi à le faire.*

+++

### Partie 1

*Les cellules commençant par `%%bash` sont interprétées comme des
commandes bash, comme dans un terminal* :

```{code-cell} ipython3
%%bash --login
clang++ pbm-affiche.cpp -o pbm-affiche
```

```{code-cell} ipython3
%%bash --login
./pbm-affiche
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("pbm/smiley-inverse.pbm")      # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
%%bash --login
clang++ pbm-tout-en-un.cpp -o pbm-tout-en-un
```

```{code-cell} ipython3
%%bash --login
./pbm-tout-en-un
```

```{code-cell} ipython3
# Vérification d'une des images obtenues
from open_ppm import open_ppm               # importe la commande open_ppm fournie
im = open_ppm("pbm/code.pbm")               # charge l'image
im.resize((160, 160))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
from open_ppm import open_ppm               # importe la commande open_ppm fournie
im = open_ppm("pbm/smiley.pbm")               # charge l'image
im.resize((80, 80))                         # affiche l'image avec une taille donnée
```

### Partie 2

```{code-cell} ipython3
%%bash --login
clang++ pgm-tout-en-un.cpp -o pgm-tout-en-un
```

```{code-cell} ipython3
%%bash --login
./pgm-tout-en-un
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("pgm/brain.pgm")               # charge l'image
im.resize((100, 68))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("pgm/brain-inverse.pgm")       # charge l'image
im.resize((100, 68))                         # affiche l'image avec une taille donnée
```

### Partie 3

```{code-cell} ipython3
%%bash --login
clang++ sobel-tout-en-un.cpp -o sobel-tout-en-un
```

```{code-cell} ipython3
! ./sobel-tout-en-un
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/Willis.512.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/Baboon.512.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/Billes.256.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/Embryos.512.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/House.256.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
%%bash --login
clang++ seuillage-tout-en-un.cpp -o seuillage-tout-en-un
```

```{code-cell} ipython3
! ./seuillage-tout-en-un
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage/Willis.512.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage/Billes.256.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage/House.256.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage_double/House.256.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage_double/Billes.256.pgm")        # charge l'image
im.resize((256*im.width // im.height, 256))  # affiche l'image avec une taille donnée
```

### Partie 4

```{code-cell} ipython3
%%bash --login
make pgm-test
```

```{code-cell} ipython3
%%bash --login
make sobel-test
```

```{code-cell} ipython3
%%bash --login
make seuillage-test
```

```{code-cell} ipython3
%%bash --login
./pgm-test
```

```{code-cell} ipython3
%%bash --login
./sobel-test
```

```{code-cell} ipython3
%%bash --login
./seuillage-test
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("pgm/brain-inverse.pgm")       # charge l'image
im.resize((100, 68))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("sobel/Baboon.512.pgm")       # charge l'image
im.resize((100, 68))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage/Embryos.512.pgm")       # charge l'image
im.resize((100, 68))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("seuillage_double/Willis.512.pgm")       # charge l'image
im.resize((100, 68))                         # affiche l'image avec une taille donnée
```

### Partie 5

*A compléter*

```{code-cell} ipython3
%%bash --login
make ppm-test
```

```{code-cell} ipython3
%%bash --login
make gris-couleurs-test
```

```{code-cell} ipython3
%%bash --login
./ppm-test
```

```{code-cell} ipython3
%%bash --login
./gris-couleurs-test
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("ppm/Baboon.512.ppm")       # charge l'image
im.resize((100, 68))                         # affiche l'image avec une taille donnée
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("gris-couleurs/Baboon.512.pgm")       # charge l'image
im.resize((100, 68))                         # affiche l'image avec une taille donnée
```

### Partie 6

*A compléter*

```{code-cell} ipython3
%%bash --login
make superpixel-test
```

```{code-cell} ipython3
%%bash --login
./superpixel-test
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("superpixel/Baboon.512.ppm")       # charge l'image
im.resize((100, 68))    
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("superpixel/Billes.256.ppm")       # charge l'image
im.resize((100, 68))    
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("superpixel/Embryos.512.ppm")       # charge l'image
im.resize((100, 68))    
```

```{code-cell} ipython3
# affichage de l'image crée
from open_ppm import open_ppm                # importe la commande open_ppm fournie
im = open_ppm("superpixel/Willis.512.ppm")       # charge l'image
im.resize((100, 68))    
```

## Organisation du travail

*Dans le cadre du projet, nous avons travaillé à deux sur ce projet. Chacun d’entre nous a contribué à différentes parties du projet et nous avons partagé le code grâce à un dépôt GitHub personnel, ceci afin de sécuriser nos travaux et de collaborer efficacement à distance, tout en répartissant les tâches selon nos compétences et disponibilités. Nous avons codé, testé et intégré nos fonctionnalités pendant 45 heures. Nous n’avons pas bénéficié d’un accompagnement autre que celui de notre prof en TP. Néanmoins, nous avons échangé avec assiduité pour nous aider à résoudre les problèmes au fur et à mesure et à valider nos implémentations.*

+++

## Prise de recul

*Au sein du projet, nous avons rencontré diverses difficultés de compréhension, mais également de gestion autour de différents points tels que le traitement des images PPM, ainsi que la mise en œuvre correcte des filtres de Sobel et du seuillage sur les images PGM, et la coordination des différentes parties du code entre les deux membres du binôme. Nous avons appris à manipuler des images en niveaux de gris, à faire des filtres d’intensité horizontale et verticale, ainsi que le rendu et l’écriture des fichiers PPM. Si nous devions refaire le projet, nous commencerions par organiser plus en amont le travail autour de la planification des tâches et la structure du code dans le but de mieux intégrer le code, puis nous automatiserions davantage la génération et la visualisation des diverses images au travail.*

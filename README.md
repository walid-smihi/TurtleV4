# TurtleV4

## Présentation du projet
Projet réalisé dans le cadre des cours (UE de compilation).

L'objectif de ce projet est de créer un interpréteur pour un langage permettant de déplacer une ou plusieurs tortues dans un jardin représenté par une grille. Les spécificités du langage sont détaillées dans : https://leria-info.univ-angers.fr/~fabien.garreau/enseignements/compilation/Projet_2025-2026/turtl.php

Ce projet sert à travailler des notions de cours comme l'analyse lexicale et syntaxique, la construction d'un AST, l'exécution/interprétation d'instructions, et l'intégration avec une interface graphique.

## Compilation et exécution
- Première compilation (build propre) :
  ```bash
  mkdir -p src/build
  cd src/build
  qmake ../projet.pro
  make
  ```
- Exécution (depuis `src/build/`) :
  ```bash
  ./tortue ../fields/jardin1.txt < ../exemples/exemple1.txt
  ```

## Notes importantes (GUI et version)

### Mise à jour du sujet (tortueV3 -> tortueV4)
- Nous n’avions pas vu que l’archive de base avait été mise à jour.
- Au départ, il n’y avait pas de méthode `supprimerTortue` ni de reset complet,
  donc nous avions choisi de masquer les tortues (les déplacer hors grille et
  désactiver leurs mouvements).
- Nous avons découvert seulement le week‑end de la deadline que les fichiers GUI
  avaient changé, et nous avons ré‑adapté notre code en conséquence, ce qui
  explique le léger retard.
- Suite à ça, nous avons découvert des erreurs bloquantes qui nous ont contraints
  à modifier le GUI.

### Corrections GUI appliquées (avec avant/après)
**1) Segfault dans `supprimerTortue` (indexation incohérente)**  
Avant (bug 0/1‑based mélangé) :
```cpp
void Jardin::supprimerTortue(int numeroTortue){
    tortues.erase(tortues.begin()+numeroTortue-1);
    repaint();
}
void JardinRendering::supprimerTortue(int numeroTortue){
    delete tortues[numeroTortue];
    tortues.erase(tortues.begin()+numeroTortue-1);
    emit deleteTortue(numeroTortue);
}
```
Problème : `delete` et `erase` n’utilisent pas le même index.

Après (indexation **1‑based** cohérente avec `@n`) :
```cpp
void Jardin::supprimerTortue(int numeroTortue){
    tortues.erase(tortues.begin()+numeroTortue-1);
    repaint();
}
void JardinRendering::supprimerTortue(int numeroTortue){
    delete tortues[numeroTortue-1];
    tortues.erase(tortues.begin()+numeroTortue-1);
    emit deleteTortue(numeroTortue);
}
```

**2) Crash `std::out_of_range` pendant l’animation**  
Cause : un mouvement restait en file alors que la tortue avait déjà été supprimée.

Avant :
```cpp
void Jardin::updateTortue(EtatTortue mouvement){
    tortues.at(mouvement.getNumeroTortue()).setX(mouvement.getX());
    ...
}
void Jardin::dessinerMouvement(QPainter& p, EtatTortue mouvement){
    dessinerTrait(... tortues.at(mouvement.getNumeroTortue()) ...);
    updateTortue(mouvement);
}
```

Après (garde‑fou) :
```cpp
void Jardin::updateTortue(EtatTortue mouvement){
    if (mouvement.getNumeroTortue() >= tortues.size()) return;
    tortues.at(mouvement.getNumeroTortue()).setX(mouvement.getX());
    ...
}
void Jardin::dessinerMouvement(QPainter& p, EtatTortue mouvement){
    if (mouvement.getNumeroTortue() >= tortues.size()) return;
    dessinerTrait(... tortues.at(mouvement.getNumeroTortue()) ...);
    updateTortue(mouvement);
}
```

### Recharge du jardin (résolution)
- Nous étions bloqués car `jardin` chargeait bien les données, mais l’affichage
  restait incohérent quand un décor avait déjà été initialisé.
- Résolution : reset logique côté driver (vidage de la file de mouvements,
  suppression des tortues visibles, puis `nettoyerJardin()` et `construction()`).
- Depuis ces modifications, `jardin` recharge correctement le décor
  (murs/vides/tortues).

## Instructions `jardin` et `tortues` (préprocesseur)
- Directives exécutées **immédiatement** par le parseur (pas stockées dans l’AST).
- Doivent être placées **dans `fonction main`**.
- Facultatives.

### `jardin 'fichier'`
- Charge un nouveau jardin à partir du fichier indiqué.
- Remplace le jardin passé en ligne de commande si présent.
- Réinitialise murs/vides/tortues avant le chargement.

### `tortues N`
- Fixe le nombre de tortues actives à `N`.
- Si `N` est supérieur au nombre actuel, des tortues sont ajoutées.
- Si `N` est inférieur, les tortues en trop sont supprimées.
- Si `tortues` n’est pas utilisé, on conserve les tortues déjà chargées.
  - Si aucune tortue n’existe (jardin sans `T`), alors il n’y a pas de tortue par défaut.
  - Si on met `tortues 1` alors qu’il n’y a aucune tortue, une tortue est créée.

### Ordre conseillé

L’ordre fonctionne dans les deux sens :
- Si `tortues` est écrit avant `jardin`, la valeur est mémorisée puis appliquée
  après le chargement.
- Si aucun `jardin` n’est fourni, la valeur est appliquée à la fin du parsing
  sur le jardin par défaut (créé au démarrage si aucun fichier n’est passé).

## Ciblage des tortues avec `@n`
- Indexation **1‑based** : `@1` = première tortue, `@2` = deuxième, etc.
- `@n` autorisé sur les instructions simples (avance, recule, saute, tourne, couleur, appel de fonction).
- `@n` autorisé sur les conditions (`mur ... @n`, `vide ... @n`).
- `@n` interdit après `tortues`, `jardin`, `si`, `tant que`, `repete` (erreur de syntaxe).

## Instruction `dessiner`
- Déclenche l’animation des mouvements déjà empilés.
- Le programme continue ensuite avec les instructions suivantes.
- Sert à forcer une animation intermédiaire sans attendre la fin du fichier
  (effet visuel dépend du modèle d’exécution en une passe).

## Ctrl+D
- Fonctionne uniquement dans le terminal quand l’entrée standard est lue.
- Si le programme est lancé avec une redirection (`./tortue < fichier.txt`), Ctrl+D n’a aucun effet.

## Logs console
- Des logs `[DEBUG]` et `[AST]` sont affichés dans la console.
- Utiles pour vérifier l’ordre d’exécution et les tortues actives.

## Cas invalides (exemple9)
Le parseur rejette les cas non valides, par exemple :
- `avance fois` (nombre obligatoire avant `fois`)
- `recule avance` (une seule instruction par ligne)
- `recule 4+` (expression incomplète)
- `couleur #1010EG` (hex invalide)
- `couleur 3 fois` (pas de `fois` pour couleur)
- `tortues 5 fois` (pas de `fois` pour tortues)
- `avance 4 fois @4 fois` (pas de `fois` après `@n`)
- `si 4 :` (condition invalide)
- `mur devant` en instruction seule
- `avance 0xFF` (base 10 uniquement)
- `si mur devant :` sans `fin si`

Pour tester un cas précis : commenter/décommenter les lignes de `src/exemples/exemple9.txt`.

## Fonctionnement général
- Le parseur construit l’AST et le programme principal (`main`), puis lance l’exécution.
- Les instructions déplacement/couleur empilent des mouvements dans le moteur graphique.
- `dessiner` force l’affichage des mouvements déjà empilés.
- Les directives `jardin` et `tortues` agissent directement sur le GUI pendant le parsing.



Projet réalisé par SMIHI Walid & TOUIJER Mohammed Amine


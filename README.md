# 🔴🟡 Puissance 4 en C (Jeu Multi-Manches)

Ce projet est une implémentation console du jeu classique Puissance 4 (Connect Four) en langage C, permettant de jouer en plusieurs manches (manches jouées jusqu'à un score maximal prédéfini).

## 🚀 Fonctionnalités

* **Jeu Multi-Manches :** La partie continue tant qu'un joueur n'a pas atteint le `pointMax` fixé au début.
* **Alternance du Premier Joueur :** Le joueur qui commence la manche alterne après chaque victoire, favorisant l'équité.
* **Affichage Console Coloré :** Utilisation des codes ANSI pour un affichage clair et distinct des pions (Rouge et Jaune) et du statut du jeu.
* **Détection de Victoire :** Vérification horizontale, verticale et des deux diagonales.
* **Gestion des Matchs Nuls :** La partie est déclarée nulle si la grille est pleine.

## 🛠️ Compilation et Exécution

### Prérequis

* Un compilateur C (comme GCC)
* Un terminal supportant les codes de couleur ANSI (la plupart des terminaux modernes le font).

### Compilation

Utilisez la commande suivante dans votre terminal (en supposant que votre code principal est dans `main.c`) :

```bash
gcc -o puissance4 main.c

./puissance4

Fichier/Section,Description
main(),Gère le cycle de vie du jeu (multi-manches) et le score global.
initialiser_grille(),Réinitialise la grille de jeu à l'état ETATVIDE pour chaque nouvelle manche.
printgrilleDec(),Affiche l'état actuel de la grille avec les indices de colonne.
jouer(),Gère la saisie utilisateur et le placement du pion dans la colonne la plus basse disponible.
verification(),Vérifie l'état de la grille pour les 4 alignements victorieux.
tour(),"Enchaîne l'affichage, le placement du coup par le joueur et la vérification de victoire."
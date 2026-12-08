# TP de synthèse — Ensea in the Shell

**ENSEA — 2A — Programmation système**

**Binôme :** Victor CORREIA et Gabriel BOUDOUX

**Date :** 8 décembre 2026

---

## Introduction

L'objectif de ce TP est de réaliser notre propre micro-shell en langage C, nommé `enseash`, en utilisant les appels système Linux.

## Question 1 — Affichage du message d'accueil et du prompt

Dans un premier temps, nous avons utilisé la fonction `write()` pour afficher les messages d'accueil.

Au départ, nous utilisions le nombre `1` comme premier argument de `write()`. Afin d'éviter les nombres magiques, nous l'avons remplacé par `STDOUT_FILENO`, défini dans la bibliothèque `unistd.h`.

Pour éviter de compter manuellement les caractères de chaque phrase, nous avons utilisé `sizeof()`.

Nous avons alors remarqué deux particularités :

- Le caractère `\n` représente un octet supplémentaire.
- En testant `sizeof("hello")`, nous avons obtenu 6 octets au lieu de 5. Après quelques recherches, nous avons compris que cela était dû au caractère de fin de chaîne `\0`.

Enfin, nous avons supprimé le retour à la ligne après le prompt `enseash %`, puisque l'utilisateur doit pouvoir saisir sa commande sur la même ligne.

Nous avons également ajouté des commentaires pour expliquer les différentes étapes du programme.

---

## Question 2 — Exécution de la commande saisie

### 2.a — Lecture de la commande

#### Première version

L'objectif de notre première version était simplement de lire une commande saisie par l'utilisateur, puis de la réafficher pour vérifier que la lecture fonctionnait.

Nous avons créé un tableau de 256 octets pour stocker la saisie à l'aide de la fonction `read()`.

Cependant, lorsque nous saisissions la commande `ls`, le programme affichait correctement celle-ci, mais également de nombreux caractères aléatoires.

Le problème venait de l'utilisation de `sizeof(tab)` dans `write()`. Nous affichions l'intégralité du tableau de 256 octets, alors que seulement 3 octets avaient été lus (`l`, `s` et `\n`).

De plus, nous placions le caractère `\0` à la dernière case du tableau, alors qu'il devait être placé à la fin de la commande saisie.

#### Deuxième version

Pour résoudre le problème d'affichage, nous avons récupéré la valeur de retour de `read()` dans une variable `bytesRead` de type `ssize_t`.

Cette variable permet de connaître le nombre d'octets réellement lus.

Nous avons également utilisé `sizeof(tab) - 1` dans `read()` afin de réserver un octet pour le caractère de fin de chaîne `\0`.

En utilisant `bytesRead` dans `write()`, nous n'affichons désormais que les octets lus et non l'intégralité du tableau.

Cette modification a permis de supprimer l'affichage des caractères aléatoires.

Il reste cependant à placer correctement le `\0` en fonction du nombre d'octets lus, afin de pouvoir transmettre la commande à la fonction d'exécution.

### 2.b — Exécution d'une commande simple

Pour exécuter la commande sans arrêter notre shell, nous utilisons un processus père et un processus fils, créés à l'aide de `fork()`.

Nous avons découvert le type `pid_t`, qui permet de stocker la valeur de retour de `fork()`. L'utilisation de ce type plutôt que `int` permet notamment de respecter le type attendu par la fonction et d'assurer la portabilité du programme.

Le fonctionnement recherché est le suivant :

- `pid == -1` : erreur lors de la création du fils.
- `pid == 0` : le fils exécute la commande avec `execlp()`.
- `pid > 0` : le père attend la fin du fils avec `waitpid()`.

Nous avons également rencontré une erreur de déclaration implicite de `waitpid()`, résolue en ajoutant la bibliothèque `sys/wait.h`.

L'utilisation d'un processus fils est nécessaire puisque `execlp()` remplace le programme du processus qui l'appelle.

**État actuel :** l'exécution des commandes est encore en cours de débogage. La commande `ls` ne donne pas encore le résultat attendu.



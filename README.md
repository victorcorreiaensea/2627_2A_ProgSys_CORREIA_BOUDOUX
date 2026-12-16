# TP de synthèse — Ensea in the Shell

**ENSEA — 2A — Programmation système**

**Binôme :** Victor CORREIA et Gabriel BOUDOUX

**Dates :** 8 et 15 décembre 2026

---

## Introduction

L'objectif de ce TP est de réaliser notre propre micro-shell en langage C, nommé `enseash`, en utilisant les appels système Linux.

Nous travaillons sous Ubuntu avec WSL et Visual Studio Code. L'utilisation de GitHub nous permet de travailler en binôme et de conserver l'historique des différentes versions de nos programmes.

---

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

Nous avons créé un tableau `tab` de 256 octets pour stocker la saisie à l'aide de la fonction `read()`.

Cependant, lorsque nous saisissions la commande `ls`, le programme affichait correctement celle-ci, mais également de nombreux caractères aléatoires.

Le problème venait de l'utilisation de `sizeof(tab)` dans `write()`. Nous affichions l'intégralité du tableau de 256 octets, alors que seulement 3 octets avaient été lus (`l`, `s` et `\n`).

De plus, nous placions le caractère `\0` à la dernière case du tableau, alors qu'il devait être placé à la fin de la commande saisie.

#### Deuxième version

Pour résoudre le problème d'affichage, nous avons récupéré la valeur de retour de `read()` dans une variable `bytesRead` de type `ssize_t`.

Cette variable permet de connaître le nombre d'octets réellement lus.

Nous avons également utilisé `sizeof(tab) - 1` dans `read()` afin de réserver un octet pour le caractère de fin de chaîne `\0`.

En utilisant `bytesRead` dans `write()`, nous n'affichons désormais que les octets lus et non l'intégralité du tableau.

Cette modification a permis de supprimer l'affichage des caractères aléatoires.

### 2.b — Exécution d'une commande simple

#### Création du processus fils

Pour exécuter la commande sans arrêter notre shell, nous utilisons un processus père et un processus fils, créés à l'aide de `fork()`.

Nous avons découvert le type `pid_t`, qui permet de stocker la valeur de retour de `fork()`. L'utilisation de ce type plutôt que `int` permet notamment de respecter le type attendu par la fonction et d'assurer la portabilité du programme.

Le fonctionnement recherché est le suivant :

- `pid == -1` : erreur lors de la création du fils.
- `pid == 0` : le fils exécute la commande.
- `pid > 0` : le père attend la fin du fils.

Nous avons également rencontré une erreur de déclaration implicite de `waitpid()`, résolue en ajoutant la bibliothèque `sys/wait.h`.

L'utilisation d'un processus fils est nécessaire puisque les fonctions de la famille `exec` remplacent le programme du processus qui les appelle.

#### Problème rencontré lors de l'exécution

Dans notre première version, nous utilisions `execlp()` pour exécuter la commande. Cependant, lorsque nous saisissions `ls`, aucune commande ne s'exécutait.

Nous avions correctement ajouté le caractère `\0` à la fin de notre tableau, mais nous avions conservé le caractère `\n` correspondant à l'appui sur Entrée.

Le programme essayait donc d'exécuter `ls\n` au lieu de `ls`.

Avec l'aide du professeur, nous avons ajouté une boucle permettant de parcourir les caractères lus et de remplacer le `\n` par un `\0`.

#### Passage à execvp()

Nous avons également remplacé `execlp()` par `execvp()`.

Pour utiliser cette fonction, nous avons créé un tableau de pointeurs `command` :

- `command[0]` contient l'adresse de la commande stockée dans `tab`.
- `command[1]` contient `NULL`, indiquant la fin du tableau d'arguments.

Cette méthode nous permettra par la suite d'exécuter des commandes contenant plusieurs arguments.

Nous avons ainsi compris la différence entre `\0`, qui marque la fin d'une chaîne de caractères, et `NULL`, qui marque ici la fin du tableau de pointeurs.

Enfin, nous avons remplacé `waitpid()` par `wait(&status)`. Le père attend ainsi la terminaison du fils avant de poursuivre son exécution.

Après ces modifications, les commandes simples fonctionnent correctement.

### 2.c — Retour automatique au prompt

Pour permettre à l'utilisateur d'exécuter plusieurs commandes successivement, nous avons ajouté une boucle `while(1)`.

Nous avons placé dans cette boucle :

- L'affichage du prompt.
- La lecture et le traitement de la commande.
- La création du processus fils.
- L'exécution de la commande.
- L'attente de la terminaison du fils.

Les messages de bienvenue restent en dehors de la boucle afin de n'être affichés qu'une seule fois.

Nous obtenons ainsi le fonctionnement REPL (Read – Eval – Print Loop) demandé.

À ce stade, nous utilisons Ctrl+C pour arrêter le shell.

**Résultat :** la question 2 fonctionne correctement et permet d'exécuter plusieurs commandes simples successivement.

---

## Question 3 — Gestion de la sortie du shell

### Sortie avec la commande exit

Pour quitter le shell, nous devons comparer la chaîne saisie par l'utilisateur avec la chaîne `exit`.

Dans un premier temps, nous avons essayé d'utiliser `strcmp()` avec trois arguments. Nous avons ensuite compris que cette fonction ne prend que deux arguments, contrairement à `strncmp()`.

Nous avons donc utilisé `strncmp()`, disponible dans la bibliothèque `string.h`.

Cette fonction retourne 0 lorsque les caractères comparés sont identiques.

Nous avons également rencontré une difficulté liée au caractère `\n`. La chaîne utilisée pour la comparaison doit correspondre au contenu de notre tableau, selon que le retour à la ligne a déjà été supprimé ou non.

Lorsque la commande `exit` est reconnue, nous affichons le message `Bye Bye...` et utilisons `break` pour sortir de la boucle principale.

Cette vérification doit être réalisée avant le `fork()`, car nous souhaitons arrêter le shell lui-même et non son processus fils.

### Sortie avec Ctrl+D

Pour gérer Ctrl+D, nous avons réutilisé la variable `bytesRead` introduite dans la question 2.

Nous avons compris que la fonction `read()` peut retourner :

- Une valeur positive lorsque des octets ont été lus.
- 0 lorsque la fin de fichier est atteinte.
- -1 lorsqu'une erreur de lecture survient.

Lorsque l'utilisateur effectue Ctrl+D sur une ligne vide, `read()` retourne 0.

Il suffit donc de tester cette valeur, d'afficher le message d'au revoir et de sortir de la boucle avec `break`.

**Résultat :** le shell peut désormais être quitté avec la commande `exit` ou avec Ctrl+D.

---

## Question 4 — Affichage du code de retour et des signaux

## Objectif 

Dans la question 4 on cherche à renvoyer automatiquement dans le terminal le status de la commande précédente, après libération du terminal suite à l'exécution normale de la commande ou l'arrêt forcé par un signal.

## Méthode employée 

Pour faire ceci on créé un buffer qui est nommé ici `command_return`, celui ci va être rempli par la fonction `snprintf` qui fonctionne comme un `printf` classique mais écrit dans un buffer donné en paramètre. 

On utilise le fonction `WIFEXITED` qui prend `true` si au moins un des processus fils fini correctement, alors on utilise `WEXITSTATUS` qui nous donne le status final du fils à son arrêt. 
Dans le cas ou le processus fils se termine de manière anormale, on utilise la fonction `WIFSIGNALED` qui prend alors la valeur `true` puis on utilise `WTERMSIG` qui donne le code du signal de terminaison. 
On écrit tout dans le buffer qui vient compléter à l'écriture du teminal. 

---

## Question 5 — Mesure du temps d'exécution

## Objectif 

Dans cette partie on veut rajouter la durée d'exécution de la tâche précédente dans le terminal.

## Méthode employée 

On utilise la fonction `clock_gettime` pour commencer un timer à la création du processus fils puis on l'arrête après sa mort. En faisant la différence de temps on obtient le temps d'exécution. 

On fait l'affichage par la même méthode que dans la question précédente. 

---

## Question 6 — Exécution d'une commande avec arguments

### Objectif

Jusqu'à présent, notre shell permettait uniquement d'exécuter des commandes simples comme `ls` ou `date`.

Lorsque nous saisissions `ls -l`, le programme cherchait un exécutable portant le nom complet `ls -l`, alors que `-l` est un argument de la commande `ls`.

L'objectif est donc de découper la saisie de l'utilisateur en plusieurs chaînes de caractères.

### Première approche : utilisation de strtok_r()

Nous avons découvert la fonction `strtok_r()`, disponible dans la bibliothèque `string.h`, qui permet de découper une chaîne de caractères à partir d'un séparateur.

Dans notre cas, nous utilisons l'espace comme séparateur.

Au départ, nous avons rencontré des difficultés pour comprendre la différence entre les deux pointeurs utilisés :

- `complex` : pointeur vers le mot récupéré.
- `tabcomplex` : pointeur de sauvegarde permettant de reprendre le découpage.

Lors de nos premiers tests avec `ls ls ls` ou `dir dir dir`, nous affichions parfois le reste de la chaîne au lieu du mot récupéré, car nous utilisions le mauvais pointeur dans `write()`.

### Deuxième approche : récupération de chaque mot

Nous avons ensuite essayé de parcourir `tabcomplex` avec une boucle `for`.

Cependant, cette méthode permettait seulement d'afficher les caractères un à un, sans réellement découper les différents mots.

Nous avons alors essayé d'utiliser une boucle `while` et de remplacer directement `tab` par `tabcomplex` après chaque découpage.

Cette méthode ne fonctionnait pas, car `tab` est un tableau de caractères et non un pointeur auquel nous pouvons réaffecter une adresse.

Nous avons finalement compris le fonctionnement de `strtok_r()` :

- Lors du premier appel, nous transmettons le tableau `tab`.
- Lors des appels suivants, nous transmettons `NULL` pour poursuivre le découpage précédent.
- Le pointeur de sauvegarde doit rester le même pendant tous les appels.
- Lorsque la fonction ne trouve plus de mot, elle retourne `NULL`.

Nous avons également compris que la condition d'arrêt de notre boucle devait porter sur `complex` et non sur `tab`.

Nous avons testé le découpage en affichant chaque mot séparément avec `write()`.

### Troisième approche : remplissage du tableau de pointeurs

Une fois le découpage compris, nous avons remplacé l'affichage de chaque mot par son stockage dans le tableau `command`.

Nous utilisons un compteur `i`, initialisé à 0, qui est incrémenté chaque fois qu'un nouveau mot est récupéré.

Pour une commande comme `ls -l -a`, le tableau recherché est le suivant :

| Indice | Contenu |
|---|---|
| `command[0]` | `ls` |
| `command[1]` | `-l` |
| `command[2]` | `-a` |
| `command[3]` | `NULL` |

Il est important de terminer le tableau par `NULL` pour que `execvp()` puisse identifier la fin des arguments.

Il faut également limiter le nombre de mots à 9 puisque notre tableau contient 10 pointeurs et qu'une case doit être réservée à `NULL`.

L'appel à `execvp()` reste identique à celui de la question 2. C'est uniquement le remplissage du tableau de pointeurs qui évolue.

### Compréhension des arguments

Nous avons notamment étudié les arguments de la commande `ls` :

- `ls` : affiche les fichiers et dossiers visibles.
- `ls -a` : affiche également les fichiers cachés.
- `ls -l` : affiche les informations détaillées des fichiers.
- `ls -a -l` : combine les deux options.

Nous avons compris que notre shell n'interprète pas lui-même les arguments. Il les transmet simplement au programme à exécuter, qui se charge de les interpréter.

**État actuel :** le découpage de la commande et le remplissage du tableau de pointeurs sont réalisés. Il reste à vérifier le `NULL` final, la gestion de la capacité du tableau et à valider l'ensemble des tests.

---

## Travail en binôme et utilisation de GitHub

Tout au long du TP, nous avons utilisé GitHub pour conserver les différentes versions de notre code.

Nous avons appris à utiliser les principales commandes Git :

- `git add` : préparer les modifications.
- `git commit` : enregistrer une nouvelle version.
- `git push` : envoyer les commits sur GitHub.
- `git pull` : récupérer les modifications du binôme.
- `git status` : vérifier l'état du dépôt.

Nous avons également rencontré des problèmes de branches divergentes lorsque nous travaillions simultanément sur le projet.

L'utilisation de `git pull --no-rebase` nous permet de fusionner nos modifications tout en conservant l'historique de nos commits.

Le suivi du fichier exécutable `enseash` a également provoqué des difficultés lors des fusions. Nous avons compris qu'un fichier compilé ne nécessite pas d'être suivi par Git puisqu'il peut être régénéré à partir des fichiers sources.

Cette organisation nous permet de conserver une trace de nos erreurs, de nos corrections et de notre progression pendant le TP.

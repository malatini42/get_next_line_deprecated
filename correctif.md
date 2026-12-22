# Correctifs de get_next_line

## Un reste par fichier

Avec un tampon de dix octets, le premier fichier contient `A\ntail` et le
second `B\n`. En passant au second juste après avoir lu A, la version
classique de `dee3054` renvoyait **tailB**. Le reste du premier fichier
était partagé entre tous les appels.

```c
// Avant, un reste unique dans la version classique
static char *s;

// Après, une entrée par descripteur ayant des données en attente
r = lookup(fd, head);
```

Le bonus utilisait un tableau de 10 240 pointeurs et acceptait encore
l’indice 10 240, alors que le dernier indice valide était 10 239.
La liste dynamique évite cette limite et libère chaque entrée épuisée.
Une recherche coûte au plus un parcours de la liste des flux en attente.
Les deux archives utilisent les mêmes sources via des liens symboliques.
Sous Windows, clone le dépôt dans le système de fichiers Linux de WSL.

## Éviter de recopier une ligne à chaque lecture

```diff
- joined = gnl_strjoin(*stash, buffer);
+ if (reserve(r, chunk) == ERROR)
+     return (ERROR);
+ n = read(r->fd, r->data + r->end, chunk);
```

Auparavant, chaque morceau entraînait une nouvelle copie de tout le préfixe.
Avec des morceaux d’un octet, une ligne de longueur N demandait environ
1 + 2 + … + N copies de caractères. Le nouveau tampon grandit par doublement.
Le curseur reprend la recherche du séparateur au premier octet encore inconnu.
Le coût cumulé devient linéaire en longueur de ligne.

Sur ce Mac, trois exécutions par version avec Clang, optimisation `-O2`,
une ligne de 16 384 caractères et `BUFFER_SIZE=1` ont donné un temps CPU
médian de 42,7 ms avant et 7,6 ms après. La mesure entoure un seul appel,
hors création du fichier. Ce résultat dépend de la machine.

## Distinguer une erreur de la fin de fichier

```diff
- if (!*line)
-     return (DONE);
+ if (!*line)
+     return (gnl_release(fd, head), ERROR);
```

Le [dossier historique de correction](tester/manual_correction_sandbox/README.txt)
proposait de remplacer chaque allocation à la main. Le [testeur C](tester/test_faults.c)
fait échouer successivement chaque allocation sur une ligne de 65 537 octets.
Il vérifie le statut, le pointeur rendu et le nombre de blocs encore vivants.
Le remplacement de `read`, `malloc` et `free` concerne uniquement le binaire
de test. Le test simule aussi une interruption puis une erreur d’entrée-sortie.

## Reproduire les vérifications

```sh
for size in 1 2 10 42 1024
do
    make test BUFFER_SIZE="$size" || exit 1
done
```

Le Makefile mémorise la taille utilisée. Quand elle change, les objets sont
recompilés. Les tests classiques et bonus sont liés aux archives produites.
Les [tests de flux](tester/test_streams.c) alternent 24 fichiers, lisent un
tube encore ouvert, vérifient les lignes vides, l’UTF-8, les fins de fichier
répétées et une ligne de 1 Mio. Deux compilations séparées vérifient aussi
le rejet des tailles 0 et −1. GitHub Actions reste à déclenchement manuel.

# 📖 get_next_line — lire un fichier progressivement

> Une ligne à la fois, même lorsque les données arrivent par petits morceaux.

![Aperçu du projet get_next_line](./gnl.png)

## 🎯 Le défi

`get_next_line` lit depuis un descripteur de fichier et renvoie la prochaine ligne disponible. L’appelant répète la fonction jusqu’à la fin du fichier. Le tampon peut être petit, la ligne peut être longue, et plusieurs descripteurs peuvent être ouverts en même temps.

Le projet est une bonne porte d’entrée vers les entrées/sorties Unix : on ne suppose pas qu’un seul `read` suffit, et il faut conserver ce qui a déjà été lu au-delà de la ligne courante.

## 🧠 Notions travaillées

- descripteurs de fichiers et appels `read`;
- lecture incrémentale et gestion de l’EOF;
- état conservé entre deux appels;
- allocations, chaînes et libération des tampons;
- gestion de plusieurs descripteurs dans la partie bonus.

## 🛠️ Compiler et vérifier

```sh
make
make test
make norminette
```

Le dépôt inclut un testeur avec des scénarios de fichiers vides, de dernière ligne sans `\n` et de lectures sur plusieurs descripteurs.

## 📅 Repère historique

Projet indiqué comme réalisé en **2021**; l’ancien README note **115 %** et une validation au **26 février 2021**, tandis que les en-têtes des sources sont postérieurs. La date exacte est donc à confirmer. Le sujet de 42 a changé depuis. Une révision ultérieure a réorganisé les fichiers et aligné le style sur la Norminette v3; le nom `get_next_line_deprecated` signale cette différence de contexte.

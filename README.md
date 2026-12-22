# 📖 get_next_line · Lire un fichier une ligne à la fois

**42 · Tronc commun · C · 2021 · Résultat historique de 115 %**

Le défi était de lire une ligne sans connaître sa longueur à l’avance.
Un seul appel à `read` peut ramener un demi-mot ou plusieurs lignes.
Il faut donc conserver les caractères qui serviront à l’appel suivant.

![Aperçu du projet get_next_line](./gnl.png)

[Vidéo du projet](https://youtu.be/pvmtqcQu4J0) · [Correctifs expliqués](correctif.md) · [Windows via WSL 2](WINDOWS.md)

## 🧩 Où passent les caractères en trop ?

Avec un tampon de cinq octets, lire le texte `un\ndeux\n` donne ce déroulement.

```text
Première lecture     [u n ↵ d e]   → renvoie « un » et garde « de »
Deuxième lecture     [u x ↵]       → assemble « de » et « ux »
Appel suivant        [fin]         → indique la fin du fichier
```

En alternant deux fichiers, chacun garde ses propres caractères en attente.
La bibliothèque classique et le bonus partagent aujourd’hui cette logique.

## 🛠️ Compiler et tester

Depuis la racine, sur macOS, Linux ou dans Ubuntu sous WSL 2, lance les commandes suivantes.

```sh
make
make bonus
make test BUFFER_SIZE=1
make test BUFFER_SIZE=42
make norminette
```

Le projet produit `libgnl.a` et `libgnl_bonus.a`. Choisis une seule archive
pour ton programme. Les tests utilisent un compilateur C et Make. Le contrôle
de style nécessite la Norminette v3, installable dans un environnement Python
virtuel avec `python3 -m pip install norminette==3.3.60`.

## Utiliser l’interface de cette promotion

```c
#include "get_next_line.h"
#include <stdio.h>

int main(void)
{
    char *line;
    int status;

    while ((status = get_next_line(STDIN_FILENO, &line)) == SUCCESS)
    {
        puts(line);
        free(line);
    }
    return (status == ERROR);
}
```

Enregistre cet exemple dans `exemple.c`, puis essaie-le avec une dernière ligne sans saut de ligne.

```sh
cc -Wall -Wextra -Werror -Iget_next_line/include exemple.c libgnl.a -o exemple
printf 'un\ndeux' | ./exemple
```

| Retour | Que faire de la ligne ? |
| --- | --- |
| `1` | Lire la chaîne sans le séparateur LF, puis appeler `free`. Une ligne vide est valide. |
| `0` | La lecture est terminée. Le pointeur vaut `NULL`. |
| `-1` | Une erreur est survenue. Le pointeur de sortie, s’il est fourni, est remis à `NULL`. |

Si tu arrêtes la lecture avant la fin, appelle `gnl_clear(fd)` avant `close(fd)`.
Le système peut réutiliser ce numéro pour un autre fichier. La bibliothèque
traite des flux de texte bloquants, avec des appels successifs depuis un seul
thread. Les lectures interrompues par un signal sont reprises. Les autres
erreurs abandonnent le fragment courant.

## 📅 Repère historique

Le README d’origine indique une validation le 26 février 2021. Certaines
sources bonus sont datées de mars. Le sujet a évolué depuis cette promotion.
La signature à deux arguments et le traitement de la dernière ligne suivent
ici le comportement testé sur la branche historique du dépôt.

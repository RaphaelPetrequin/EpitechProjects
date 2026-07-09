# Bibliothèque Standard GLaDOS

La bibliothèque standard GLaDOS fournit des fonctions communes pour les mathématiques, la manipulation de chaînes, les entrées/sorties, et plus encore.

---

## Importer la Bibliothèque Standard

### Tout Importer

```uwu
bring * from "stdlib/all.uwu"
```

### Importer des Modules Spécifiques

```uwu
bring * from "stdlib/math.uwu"
bring * from "stdlib/string.uwu"
bring * from "stdlib/io.uwu"
bring * from "stdlib/list.uwu"
bring * from "stdlib/memory.uwu"
bring * from "stdlib/algorithm.uwu"
```

### Importer des Fonctions Spécifiques

```uwu
bring abs, min, max from "stdlib/math.uwu"
bring strlen, strcmp from "stdlib/string.uwu"
```

---

## Module Math (`stdlib/math.uwu`)

### Opérations de Base

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `abs(x)` | `int -> int` | Valeur absolue |
| `min(a, b)` | `int, int -> int` | Minimum de deux valeurs |
| `max(a, b)` | `int, int -> int` | Maximum de deux valeurs |
| `min3(a, b, c)` | `int, int, int -> int` | Minimum de trois valeurs |
| `max3(a, b, c)` | `int, int, int -> int` | Maximum de trois valeurs |
| `clamp(x, lo, hi)` | `int, int, int -> int` | Contraindre une valeur dans un intervalle |

### Puissances et Racines

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `pow(base, exp)` | `int, int -> int` | Puissance entière |
| `sqrt_int(x)` | `int -> int` | Racine carrée entière |

### Division

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `div(a, b)` | `int, int -> int` | Division entière |
| `mod(a, b)` | `int, int -> int` | Opération modulo |
| `divmod(a, b)` | `int, int -> list int` | Retourne [quotient, reste] |

### Prédicats

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `is_even(x)` | `int -> bool` | Vérifie si pair |
| `is_odd(x)` | `int -> bool` | Vérifie si impair |
| `is_positive(x)` | `int -> bool` | Vérifie si positif |
| `is_negative(x)` | `int -> bool` | Vérifie si négatif |
| `is_zero(x)` | `int -> bool` | Vérifie si zéro |

### Exemple

```uwu
bring * from "stdlib/math.uwu"

~ int x = abs(-42)           >.< 42
~ int m = min(10, 20)        >.< 10
~ int p = pow(2, 10)         >.< 1024
~ int c = clamp(150, 0, 100) >.< 100
~ bool pair = is_even(42)    >.< true
```

---

## Module String (`stdlib/string.uwu`)

### Longueur et Accès

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `strlen(s)` | `string -> int` | Longueur de la chaîne |
| `char_at(s, i)` | `string, int -> char` | Caractère à l'index |
| `is_empty(s)` | `string -> bool` | Vérifie si vide |

### Comparaison

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `strcmp(a, b)` | `string, string -> int` | Compare les chaînes (-1, 0, 1) |
| `str_equals(a, b)` | `string, string -> bool` | Vérifie l'égalité |

### Recherche

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `str_find(s, c)` | `string, char -> int` | Trouve la première occurrence (-1 si non trouvé) |
| `str_contains(s, c)` | `string, char -> bool` | Vérifie si contient le caractère |
| `str_count(s, c)` | `string, char -> int` | Compte les occurrences |

### Extraction

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `substr(s, debut, lon)` | `string, int, int -> string` | Extrait une sous-chaîne |
| `str_first(s)` | `string -> char` | Premier caractère |
| `str_last(s)` | `string -> char` | Dernier caractère |

### Transformation

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `str_reverse(s)` | `string -> string` | Inverse la chaîne |
| `str_repeat(s, n)` | `string, int -> string` | Répète la chaîne n fois |
| `str_concat(a, b)` | `string, string -> string` | Concatène les chaînes |

### Classification des Caractères

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `is_digit(c)` | `char -> bool` | Vérifie si chiffre (0-9) |
| `is_alpha(c)` | `char -> bool` | Vérifie si lettre (a-z, A-Z) |
| `is_alnum(c)` | `char -> bool` | Vérifie si alphanumérique |
| `is_space(c)` | `char -> bool` | Vérifie si espace blanc |
| `is_upper(c)` | `char -> bool` | Vérifie si majuscule |
| `is_lower(c)` | `char -> bool` | Vérifie si minuscule |

### Conversion de Caractères

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `to_upper(c)` | `char -> char` | Convertit en majuscule |
| `to_lower(c)` | `char -> char` | Convertit en minuscule |
| `digit_to_int(c)` | `char -> int` | Convertit caractère chiffre en int |
| `int_to_digit(n)` | `int -> char` | Convertit int en caractère chiffre |

### Exemple

```uwu
bring * from "stdlib/string.uwu"

~ string s = "Bonjour, Monde !"
~ int longueur = strlen(s)              >.< 16
~ char premier = char_at(s, 0)          >.< 'B'
~ bool a_o = str_contains(s, 'o')       >.< true
~ string inv = str_reverse(s)           >.< "! ednoM ,ruojnoB"
~ string sub = substr(s, 0, 7)          >.< "Bonjour"
```

---

## Module I/O (`stdlib/io.uwu`)

### Sortie

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `print(s)` | `string -> nothing` | Affiche une chaîne |
| `println(s)` | `string -> nothing` | Affiche une chaîne avec retour à la ligne |
| `print_int(n)` | `int -> nothing` | Affiche un entier |
| `print_bool(b)` | `bool -> nothing` | Affiche un booléen |
| `print_char(c)` | `char -> nothing` | Affiche un caractère |
| `newline()` | `nothing -> nothing` | Affiche un retour à la ligne |

### Entrée

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `read_line()` | `nothing -> string` | Lit une ligne depuis stdin |
| `read_int()` | `nothing -> int` | Lit et parse un entier |

### Exemple

```uwu
bring * from "stdlib/io.uwu"

~ println("Quel est votre nom ?")
~ string nom = read_line()
~ print("Bonjour, ")
~ println(nom)
```

---

## Module List (`stdlib/list.uwu`)

### Opérations de Base

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `list_len(lst)` | `list T -> int` | Longueur de la liste |
| `list_empty(lst)` | `list T -> bool` | Vérifie si vide |
| `list_head(lst)` | `list T -> T` | Premier élément |
| `list_tail(lst)` | `list T -> list T` | Liste sans le premier élément |
| `list_last(lst)` | `list T -> T` | Dernier élément |

### Modification

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `list_append(lst, x)` | `list T, T -> list T` | Ajoute un élément à la fin |
| `list_prepend(lst, x)` | `list T, T -> list T` | Ajoute un élément au début |
| `list_concat(a, b)` | `list T, list T -> list T` | Concatène les listes |

### Accès

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `list_get(lst, i)` | `list T, int -> T` | Obtient l'élément à l'index |
| `list_set(lst, i, x)` | `list T, int, T -> list T` | Définit l'élément à l'index |

### Recherche

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `list_contains(lst, x)` | `list int, int -> bool` | Vérifie si contient l'élément |
| `list_find(lst, x)` | `list int, int -> int` | Trouve l'index de l'élément |

### Transformation

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `list_reverse(lst)` | `list T -> list T` | Inverse la liste |
| `list_take(lst, n)` | `list T, int -> list T` | Prend les n premiers éléments |
| `list_drop(lst, n)` | `list T, int -> list T` | Supprime les n premiers éléments |

### Exemple

```uwu
bring * from "stdlib/list.uwu"

~ list int nums = [1, 2, 3, 4, 5]
~ int longueur = list_len(nums)      >.< 5
~ int premier = list_head(nums)      >.< 1
~ list int reste = list_tail(nums)   >.< [2, 3, 4, 5]
~ nums = list_append(nums, 6)        >.< [1, 2, 3, 4, 5, 6]
~ list int inv = list_reverse(nums)
```

---

## Module Memory (`stdlib/memory.uwu`)

### Allocation

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `alloc(taille)` | `int -> pointew` | Alloue de la mémoire |
| `free(ptr)` | `pointew -> nothing` | Libère la mémoire |
| `realloc(ptr, ancien, nouveau)` | `pointew, int, int -> pointew` | Réalloue avec nouvelle taille |

### Lecture/Écriture

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `mem_read(ptr, idx)` | `pointew, int -> int` | Lit depuis la mémoire |
| `mem_write(ptr, idx, val)` | `pointew, int, int -> nothing` | Écrit dans la mémoire |

### Utilitaires

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `mem_fill(ptr, taille, val)` | `pointew, int, int -> nothing` | Remplit la mémoire avec une valeur |
| `mem_copy(src, dst, taille)` | `pointew, pointew, int -> nothing` | Copie la mémoire |
| `mem_zero(ptr, taille)` | `pointew, int -> nothing` | Met la mémoire à zéro |

### Exemple

```uwu
bring * from "stdlib/memory.uwu"

~ pointew arr = alloc(10)
~ mem_zero(arr, 10)
~ mem_write(arr, 0, 42)
~ int val = mem_read(arr, 0)  >.< 42
~ free(arr)
```

---

## Module Algorithm (`stdlib/algorithm.uwu`)

### Tri

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `sort(lst)` | `list int -> list int` | Trie la liste (croissant) |
| `sort_desc(lst)` | `list int -> list int` | Trie la liste (décroissant) |

### Agrégation

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `sum(lst)` | `list int -> int` | Somme des éléments |
| `product(lst)` | `list int -> int` | Produit des éléments |
| `list_min(lst)` | `list int -> int` | Élément minimum |
| `list_max(lst)` | `list int -> int` | Élément maximum |

### Exemple

```uwu
bring * from "stdlib/algorithm.uwu"

~ list int nums = [3, 1, 4, 1, 5, 9, 2, 6]
~ list int trie = sort(nums)       >.< [1, 1, 2, 3, 4, 5, 6, 9]
~ int total = sum(nums)            >.< 31
~ int minimum = list_min(nums)     >.< 1
~ int maximum = list_max(nums)     >.< 9
```

---

## Exemple Complet

```uwu
>.< Tout importer
bring * from "stdlib/all.uwu"

fun main nothing -> int
~ >.< Exemples mathématiques
~ int x = abs(-42)
~ println("Valeur absolue de -42 : {x}")
~
~ >.< Exemples de chaînes
~ string salutation = "Bonjour, Monde !"
~ int longueur = strlen(salutation)
~ println("Longueur de la salutation : {longueur}")
~
~ >.< Exemples de listes
~ list int nombres = [5, 2, 8, 1, 9]
~ list int trie = sort(nombres)
~ print("Trié : ")
~ loop each n in trie
~   print_int(n)
~   print(" ")
~ noloop
~ newline()
~
~ >.< Exemple mémoire
~ pointew buffer = alloc(100)
~ mem_fill(buffer, 100, 0)
~ mem_write(buffer, 0, 42)
~ int val = mem_read(buffer, 0)
~ println("Valeur mémoire : {val}")
~ free(buffer)
~
~ push 0
nofun

~ main()
```
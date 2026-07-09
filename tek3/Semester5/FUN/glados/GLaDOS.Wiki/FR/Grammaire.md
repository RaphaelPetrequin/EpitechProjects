# Grammaire Formelle du Langage GLaDOS (.uwu)

Ce document décrit la grammaire formelle du langage GLaDOS en BNF (Backus-Naur Form).

---

## Table des Matières

1. [Grammaire Principale](#grammaire-principale)
2. [Expressions](#expressions)
3. [Types](#types)
4. [Opérations Mémoire](#opérations-mémoire)
5. [Identifiants et Éléments Lexicaux](#identifiants-et-éléments-lexicaux)
6. [Fonctions Intégrées](#fonctions-intégrées)
7. [Variables Spéciales](#variables-spéciales)
8. [Priorité des Opérateurs](#priorité-des-opérateurs)
9. [Exemples](#exemples)

---

## Grammaire Principale

```bnf
Programme ::= EspacesOuCommentaires Import* Fonction* Instruction* EspacesOuCommentaires EOF

Import ::= "bring" Espace FonctionsImportees EspacesOuCommentaires "from" Espace CheminFichier

FonctionsImportees ::= "*" | Identifiant ("," Identifiant)*

CheminFichier ::= (AlphaNum | "." | "/" | "_" | "-")+

Fonction ::= "fun" Espace Identifiant Espace Parametres EspacesOuCommentaires "->" Espace Type EspacesOuCommentaires Instruction* "nofun"

Parametres ::= "nothing" | Parametre ("," Parametre)*

Parametre ::= Type Espace Identifiant

Instruction ::= "~" EspacesOuCommentaires ( BoucleTantQue | BouclePourChaque | BouclePour | Si | Retour | Afficher | Arreter | Passer | Expression )

BoucleTantQue ::= "loop" EspacesOuCommentaires "if" EspacesOuCommentaires Expression EspacesOuCommentaires Instruction* "~"? EspacesOuCommentaires "noloop"

BouclePour ::= "loop" EspacesOuCommentaires Identifiant EspacesOuCommentaires "from" EspacesOuCommentaires Expression EspacesOuCommentaires "to" EspacesOuCommentaires Expression EspacesOuCommentaires Instruction* "~"? EspacesOuCommentaires "noloop"

BouclePourChaque ::= "loop" EspacesOuCommentaires "each" EspacesOuCommentaires Identifiant EspacesOuCommentaires "in" EspacesOuCommentaires Expression EspacesOuCommentaires Instruction* "~"? EspacesOuCommentaires "noloop"

Si ::= "if" Espace Expression EspacesOuCommentaires Instruction* (BlocSinonSi)* (BlocSinon)? EspacesOuCommentaires "~"? EspacesOuCommentaires "noif"

BlocSinonSi ::= ("elif" | "else" Espace "if") Espace Expression EspacesOuCommentaires Instruction*

BlocSinon ::= "else" EspacesOuCommentaires Instruction*

Retour ::= "push" Espace Expression

Affectation ::= AffectationComposee | AffectationVariable | Reassignation

AffectationComposee ::= Identifiant Espace OperateurCompose Espace Expression

AffectationVariable ::= Type Espace Identifiant Espace "=" Espace Expression

Reassignation ::= Identifiant EspacesOuCommentaires "=" EspacesOuCommentaires Expression

OperateurCompose ::= "+=" | "-=" | "*=" | "/=" | "%="

Afficher ::= "show" Espace Expression

Arreter ::= "stop"

Passer ::= "skip"
```

---

## Expressions

Les expressions suivent une hiérarchie de priorité (de la plus basse à la plus haute) :

```bnf
Expression ::= OuLogique

OuLogique ::= EtLogique ("||" EtLogique)*

EtLogique ::= Comparaison ("&&" Comparaison)*

Comparaison ::= Additif (OperateurComparaison Additif)*

OperateurComparaison ::= "<=" | ">=" | "==" | "!=" | "<" | ">"

Additif ::= Multiplicatif (OperateurAddition Multiplicatif)*

OperateurAddition ::= "+" | "-"

Multiplicatif ::= Unaire (OperateurMultiplication Unaire)*

OperateurMultiplication ::= "*" | "/" | "%"

Unaire ::= OperateurUnaire Unaire | Postfixe

OperateurUnaire ::= "-" | "!"

Postfixe ::= Primaire AccesIndex* OperateurPostfixe?

AccesIndex ::= "[" EspacesOuCommentaires Expression EspacesOuCommentaires "]"

OperateurPostfixe ::= "++" | "--"

Primaire ::= AppelFonction | LiteralBooleen | LiteralCaractere | LiteralChaine | LiteralListe | LiteralFlottant | LiteralEntier | ExpressionParenthesee | Identifiant

AppelFonction ::= Identifiant "(" EspacesOuCommentaires (Expression ("," EspacesOuCommentaires Expression)*)? EspacesOuCommentaires ")"

LiteralBooleen ::= "true" | "false"

LiteralCaractere ::= "'" ContenuCaractere "'"

ContenuCaractere ::= CaractereEchappe | (Caractere - '\'' - '\\')

CaractereEchappe ::= "\\" ("n" | "t" | "\\" | "\"" | "'" | "r" | "0" | Caractere)

LiteralChaine ::= '"' SegmentChaine* '"'

SegmentChaine ::= ExpressionInterpolee | CaractereTexteChaine+

ExpressionInterpolee ::= "{" EspacesOuCommentaires Expression EspacesOuCommentaires "}"

CaractereTexteChaine ::= CaractereEchappe | (Caractere - '"' - '{' - '\\')

LiteralListe ::= "[" EspacesOuCommentaires (Expression ("," EspacesOuCommentaires Expression)*)? EspacesOuCommentaires "]"

LiteralFlottant ::= Chiffre+ "." Chiffre+

LiteralEntier ::= Chiffre+

ExpressionParenthesee ::= "(" EspacesOuCommentaires Expression EspacesOuCommentaires ")"
```

---

## Types

```bnf
Type ::= TypeBasique | TypePointeur | TypeListe | "nothing"

TypeBasique ::= "int" | "float" | "bool" | "char" | "string"

TypePointeur ::= "pointew"

TypeListe ::= "list" Espace Type
```

### Description des Types

| Type | Description | Exemple |
|------|-------------|---------|
| `int` | Entier signé 64 bits | `42`, `-17`, `0` |
| `float` | Nombre à virgule flottante 64 bits | `3.14`, `-0.5` |
| `bool` | Valeur booléenne | `true`, `false` |
| `char` | Caractère unique | `'a'`, `'\n'`, `'0'` |
| `string` | Chaîne de caractères | `"bonjour"`, `"ligne\n"` |
| `pointew` | Pointeur mémoire (pour opérations sur le tas) | Résultat de `mawwoc()` |
| `list Type` | Liste typée | `list int`, `list string` |
| `nothing` | Aucune valeur de retour / void | Utilisé dans les signatures de fonctions |

---

## Opérations Mémoire

Le langage fournit une gestion manuelle de la mémoire avec allocation sur le tas :

```bnf
AllocationMemoire ::= "mawwoc" "(" Expression ")"

LiberationMemoire ::= "fwee" "(" Expression ")"

LectureMemoire ::= "memwead" "(" Expression "," Expression ")"

EcritureMemoire ::= "memwwite" "(" Expression "," Expression "," Expression ")"
```

### Fonctions Mémoire

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `mawwoc(taille)` | `int -> pointew` | Alloue `taille` cellules sur le tas, retourne un pointeur |
| `fwee(ptr)` | `pointew -> nothing` | Libère la mémoire au pointeur |
| `memwead(ptr, idx)` | `pointew, int -> int` | Lit la valeur à `ptr + idx` |
| `memwwite(ptr, idx, val)` | `pointew, int, int -> nothing` | Écrit `val` à `ptr + idx` |

### Exemple Mémoire

```uwu
>.< Allouer un tableau de 10 entiers
pointew tab = mawwoc(10)

>.< Écrire des valeurs
loop i from 0 to 10
~ memwwite(tab, i, i * 2)
noloop

>.< Lire des valeurs
loop i from 0 to 10
~ int val = memwead(tab, i)
~ show val
~ show "\n"
noloop

>.< Libérer la mémoire
fwee(tab)
```

---

## Identifiants et Éléments Lexicaux

```bnf
Identifiant ::= Lettre (AlphaNum | "_")*

Lettre ::= [a-zA-Z]

AlphaNum ::= Lettre | Chiffre

Chiffre ::= [0-9]

Espace ::= CaractereEspace+

CaractereEspace ::= " " | "\t"

EspacesOuCommentaires ::= (CaractereEspace | NouvelleLigne | Commentaire)*

NouvelleLigne ::= "\n" | "\r\n"

Commentaire ::= CommentaireLigne | CommentaireBloc

CommentaireLigne ::= ">.<" (Caractere - '\n')* '\n'?

CommentaireBloc ::= "<.<" (Caractere* - ">.>") ">.>"

EOF ::= Fin de l'entrée
```

---

## Fonctions Intégrées

### Fonctions d'Entrée/Sortie

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `show(expr)` | `any -> nothing` | Affiche l'expression sur stdout |
| `input()` | `nothing -> string` | Lit une ligne depuis stdin |

### Fonctions de Chaînes

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `len(str)` | `string -> int` | Retourne la longueur de la chaîne |
| `tostr(val)` | `any -> string` | Convertit une valeur en chaîne |
| `toint(str)` | `string -> int` | Parse une chaîne en entier |
| `tofloat(str)` | `string -> float` | Parse une chaîne en flottant |
| `ord(char)` | `char -> int` | Retourne le code ASCII du caractère |
| `chr(int)` | `int -> char` | Retourne le caractère depuis le code ASCII |

### Fonctions de Listes

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `len(liste)` | `list T -> int` | Retourne la longueur de la liste |
| `head(liste)` | `list T -> T` | Retourne le premier élément |
| `tail(liste)` | `list T -> list T` | Retourne la liste sans le premier élément |
| `append(liste, elem)` | `list T, T -> list T` | Ajoute un élément à la liste |
| `concat(liste1, liste2)` | `list T, list T -> list T` | Concatène deux listes |

### Fonctions Mathématiques

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `sqrt(x)` | `float -> float` | Racine carrée |
| `pow(x, y)` | `float, float -> float` | Fonction puissance |
| `abs(x)` | `int -> int` | Valeur absolue |
| `floor(x)` | `float -> int` | Partie entière inférieure |
| `ceil(x)` | `float -> int` | Partie entière supérieure |
| `round(x)` | `float -> int` | Arrondi à l'entier le plus proche |
| `random()` | `nothing -> int` | Entier aléatoire |
| `randomRange(min, max)` | `int, int -> int` | Entier aléatoire dans l'intervalle |

### Fonctions de Types

| Fonction | Signature | Description |
|----------|-----------|-------------|
| `typeof(expr)` | `any -> string` | Retourne le nom du type en chaîne |
| `isint(expr)` | `any -> bool` | Vérifie si la valeur est un entier |
| `isfloat(expr)` | `any -> bool` | Vérifie si la valeur est un flottant |
| `isstring(expr)` | `any -> bool` | Vérifie si la valeur est une chaîne |
| `isbool(expr)` | `any -> bool` | Vérifie si la valeur est un booléen |
| `islist(expr)` | `any -> bool` | Vérifie si la valeur est une liste |

---

## Variables Spéciales

Quand un programme est exécuté avec des arguments en ligne de commande, des variables spéciales sont disponibles :

| Variable | Type | Description |
|----------|------|-------------|
| `argc` | `int` | Nombre d'arguments en ligne de commande |
| `argv` | `list string` | Liste des arguments en ligne de commande |

### Exemple d'Utilisation

```uwu
>.< Accéder aux arguments en ligne de commande
fun main nothing -> int
~ if argc < 1
~   show "Usage: programme <arg>\n"
~   push 84
~ else
~   string premier_arg = argv[0]
~   show "Premier argument: "
~   show premier_arg
~   show "\n"
~   push 0
~ noif
nofun

~ main()
```

Exécuter avec :
```bash
./glados programme.uwu "argument1" "argument2"
```

---

## Priorité des Opérateurs

La grammaire respecte la priorité des opérateurs suivante (de la plus basse à la plus haute) :

| Priorité | Opérateurs | Associativité | Description |
|----------|-----------|---------------|-------------|
| 1 | `\|\|` | Gauche | OU logique |
| 2 | `&&` | Gauche | ET logique |
| 3 | `<`, `>`, `<=`, `>=`, `==`, `!=` | Non-associatif | Comparaison |
| 4 | `+`, `-` | Gauche | Addition, Soustraction |
| 5 | `*`, `/`, `%` | Gauche | Multiplication, Division, Modulo |
| 6 | `-`, `!` | Préfixe | Négation unaire, NON logique |
| 7 | `++`, `--` | Postfixe | Incrémentation, Décrémentation |
| 8 | `[]` | Gauche | Accès par index |
| 9 | `()` | Gauche | Appel de fonction |

---

## Exemples

### Fonction Simple

```uwu
fun ajouter int a, int b -> int
~ int resultat = a + b
~ push resultat
nofun

~ int somme = ajouter(3, 4)
~ show somme
~ show "\n"
```

### Boucle avec Condition (Tant que)

```uwu
~ int i = 0
~ loop if i < 10
~   show i
~   show "\n"
~   i += 1
~ noloop
```

### Boucle avec Intervalle (Pour)

```uwu
~ loop i from 0 to 10
~   show i
~   show "\n"
~ noloop
```

### Boucle Pour Chaque (ForEach)

```uwu
~ list int nombres = [1, 2, 3, 4, 5]
~ loop each n in nombres
~   show n
~   show "\n"
~ noloop
```

### Condition avec Sinon-Si

```uwu
fun note int score -> string
~ if score >= 90
~   push "A"
~ elif score >= 80
~   push "B"
~ elif score >= 70
~   push "C"
~ elif score >= 60
~   push "D"
~ else
~   push "F"
~ noif
nofun
```

### Interpolation de Chaînes

```uwu
~ string nom = "Monde"
~ int age = 42
~ show "Bonjour {nom}, tu as {age} ans !\n"
```

### Opérations sur les Listes

```uwu
~ list int nums = [1, 2, 3]
~ nums = append(nums, 4)
~ int premier = head(nums)
~ list int reste = tail(nums)
~ int longueur = len(nums)
```

### Opérations sur les Caractères

```uwu
~ char c = 'A'
~ int code = ord(c)      >.< 65
~ char retour = chr(code)  >.< 'A'
~ show code
~ show "\n"
```

### Accès par Index

```uwu
~ string texte = "Bonjour"
~ char premier = texte[0]     >.< 'B'
~ char dernier = texte[6]     >.< 'r'

~ list int nums = [10, 20, 30]
~ int second = nums[1]     >.< 20
```

### Gestion de la Mémoire (Tableaux Dynamiques)

```uwu
fun creer_tableau int taille -> pointew
~ pointew tab = mawwoc(taille)
~ loop i from 0 to taille
~   memwwite(tab, i, 0)
~ noloop
~ push tab
nofun

fun somme_tableau pointew tab, int taille -> int
~ int total = 0
~ loop i from 0 to taille
~   int val = memwead(tab, i)
~   total += val
~ noloop
~ push total
nofun

~ pointew mon_tableau = creer_tableau(5)
~ memwwite(mon_tableau, 0, 10)
~ memwwite(mon_tableau, 1, 20)
~ memwwite(mon_tableau, 2, 30)
~ int somme = somme_tableau(mon_tableau, 5)
~ show somme
~ fwee(mon_tableau)
```

### Import depuis la Bibliothèque Standard

```uwu
bring * from "stdlib/all.uwu"

~ int resultat = abs(-42)
~ show resultat
```

### Expression Complexe

```uwu
~ int resultat = (a + b) * (c - d)
~ bool verif = x == y && z > 0
```

Arbre d'expression pour `(a + b) * (c - d) && x == y` :

```
        &&
       /  \
      *    ==
     / \  / \
    +   - x  y
   / \ / \
  a  b c  d
```

---

## Commentaires

### Commentaires sur une Ligne

```uwu
>.< Ceci est un commentaire sur une ligne
~ int x = 42  >.< Commentaire en ligne
```

### Commentaires Multi-lignes

```uwu
<.<
Ceci est un
commentaire
multi-lignes
>.>
~ int x = 42
```

---

## Mots-clés de Contrôle de Flux

| Mot-clé | Description |
|---------|-------------|
| `if` | Démarre un bloc conditionnel |
| `elif` / `else if` | Condition alternative |
| `else` | Branche par défaut |
| `noif` | Termine le bloc conditionnel |
| `loop if` | Boucle tant que |
| `loop ... from ... to` | Boucle pour avec intervalle |
| `loop each ... in` | Boucle pour chaque |
| `noloop` | Termine le bloc de boucle |
| `stop` | Sort de la boucle (comme `break`) |
| `skip` | Passe à l'itération suivante (comme `continue`) |
| `push` | Retourne une valeur depuis la fonction |

---

## Sucre Syntaxique

Le langage supporte plusieurs formes syntaxiques équivalentes :

### Fonctions sur une Ligne

```uwu
fun ajouter int a, int b -> int ~ push a + b nofun
```

Équivalent à :

```uwu
fun ajouter int a, int b -> int
~ push a + b
nofun
```

### Variantes de Sinon-Si

```uwu
~ elif condition
```

Équivalent à :

```uwu
~ else if condition
```

### Affectation Composée

```uwu
~ x += 5
```

Équivalent à :

```uwu
~ x = x + 5
```

---

## Extension de Fichier

Les fichiers source GLaDOS utilisent l'extension `.uwu`.

---

## Exécution

```bash
# Exécuter un fichier .uwu
./glados programme.uwu

# Exécuter avec des arguments
./glados programme.uwu "arg1" "arg2"

# Compiler en bytecode
./glados -c programme.uwu -o programme.gbc

# Exécuter le bytecode
./glados programme.gbc
```
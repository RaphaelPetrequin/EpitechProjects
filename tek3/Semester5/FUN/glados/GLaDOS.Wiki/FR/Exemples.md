# Exemples de Programmation GLaDOS

Ce document fournit des exemples complets de programmes GLaDOS.

---

## Table des Matières

1. [Bonjour Monde](#bonjour-monde)
2. [Variables et Types](#variables-et-types)
3. [Fonctions](#fonctions)
4. [Contrôle de Flux](#contrôle-de-flux)
5. [Boucles](#boucles)
6. [Listes](#listes)
7. [Chaînes de Caractères](#chaînes-de-caractères)
8. [Gestion de la Mémoire](#gestion-de-la-mémoire)
9. [Arguments en Ligne de Commande](#arguments-en-ligne-de-commande)
10. [Programmes Complets](#programmes-complets)

---

## Bonjour Monde

### Basique

```uwu
~ show "Bonjour, Monde !\n"
```

### Avec Fonction

```uwu
fun main nothing -> int
~ show "Bonjour, Monde !\n"
~ push 0
nofun

~ main()
```

---

## Variables et Types

### Entier

```uwu
~ int x = 42
~ int y = -17
~ int z = x + y
~ show z
~ show "\n"
```

### Flottant

```uwu
~ float pi = 3.14159
~ float rayon = 5.0
~ float aire = pi * rayon * rayon
~ show aire
~ show "\n"
```

### Booléen

```uwu
~ bool est_valide = true
~ bool est_vide = false
~ bool resultat = est_valide && !est_vide
~ show resultat
~ show "\n"
```

### Caractère

```uwu
~ char lettre = 'A'
~ char nouvelle_ligne = '\n'
~ char tabulation = '\t'
~ show lettre
~ show nouvelle_ligne
```

### Chaîne de Caractères

```uwu
~ string salutation = "Bonjour"
~ string nom = "Monde"
~ string message = salutation + ", " + nom + " !"
~ show message
~ show "\n"
```

### Interpolation de Chaînes

```uwu
~ string nom = "Alice"
~ int age = 25
~ show "Bonjour {nom}, tu as {age} ans !\n"
```

---

## Fonctions

### Fonction Basique

```uwu
fun saluer string nom -> nothing
~ show "Bonjour, "
~ show nom
~ show " !\n"
nofun

~ saluer("Monde")
```

### Fonction avec Valeur de Retour

```uwu
fun ajouter int a, int b -> int
~ push a + b
nofun

~ int resultat = ajouter(3, 4)
~ show resultat
~ show "\n"
```

### Paramètres Multiples

```uwu
fun calculer int a, int b, int c -> int
~ int temp = a + b
~ int resultat = temp * c
~ push resultat
nofun

~ show calculer(2, 3, 4)  >.< Sortie: 20
```

### Fonction Récursive

```uwu
fun factorielle int n -> int
~ if n <= 1
~   push 1
~ else
~   int sous = n - 1
~   int reste = factorielle(sous)
~   push n * reste
~ noif
nofun

~ show factorielle(5)  >.< Sortie: 120
~ show "\n"
```

### Fonction sur une Ligne

```uwu
fun double int x -> int ~ push x * 2 nofun
fun carre int x -> int ~ push x * x nofun

~ show double(21)   >.< 42
~ show "\n"
~ show carre(7)     >.< 49
~ show "\n"
```

---

## Contrôle de Flux

### Instruction Si

```uwu
~ int x = 10
~ if x > 5
~   show "x est supérieur à 5\n"
~ noif
```

### Si-Sinon

```uwu
~ int age = 18
~ if age >= 18
~   show "Tu es majeur\n"
~ else
~   show "Tu es mineur\n"
~ noif
```

### Si-Sinon Si-Sinon

```uwu
fun obtenir_note int score -> string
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

~ show obtenir_note(85)  >.< Sortie: B
~ show "\n"
```

### Conditions Imbriquées

```uwu
~ int x = 10
~ int y = 20
~ if x > 0
~   if y > 0
~     show "Les deux sont positifs\n"
~   else
~     show "Seul x est positif\n"
~   noif
~ else
~   show "x n'est pas positif\n"
~ noif
```

---

## Boucles

### Boucle Tant Que

```uwu
~ int i = 0
~ loop if i < 5
~   show i
~   show "\n"
~   i += 1
~ noloop
```

### Boucle Pour (Intervalle)

```uwu
~ loop i from 0 to 5
~   show i
~   show "\n"
~ noloop
```

### Boucle Pour Chaque

```uwu
~ list int nombres = [1, 2, 3, 4, 5]
~ loop each n in nombres
~   show n
~   show "\n"
~ noloop
```

### Break (stop)

```uwu
~ loop i from 0 to 100
~   if i == 5
~     stop
~   noif
~   show i
~   show "\n"
~ noloop
>.< Sortie: 0 1 2 3 4
```

### Continue (skip)

```uwu
~ loop i from 0 to 10
~   if i % 2 == 0
~     skip
~   noif
~   show i
~   show "\n"
~ noloop
>.< Sortie: 1 3 5 7 9
```

### Boucles Imbriquées

```uwu
~ loop i from 0 to 3
~   loop j from 0 to 3
~     show "("
~     show i
~     show ","
~     show j
~     show ") "
~   noloop
~   show "\n"
~ noloop
```

---

## Listes

### Créer des Listes

```uwu
~ list int nombres = [1, 2, 3, 4, 5]
~ list string mots = ["bonjour", "monde"]
~ list bool drapeaux = [true, false, true]
~ list int vide = []
```

### Accéder aux Éléments

```uwu
~ list int nums = [10, 20, 30, 40, 50]
~ int premier = nums[0]      >.< 10
~ int troisieme = nums[2]    >.< 30
~ int dernier = nums[4]      >.< 50
~ show premier
~ show "\n"
```

### Longueur de Liste

```uwu
~ list int nums = [1, 2, 3]
~ int longueur = len(nums)
~ show longueur  >.< 3
~ show "\n"
```

### Ajouter des Éléments

```uwu
~ list int nums = [1, 2, 3]
~ nums = append(nums, 4)
~ nums = append(nums, 5)
>.< nums est maintenant [1, 2, 3, 4, 5]
```

### Head et Tail

```uwu
~ list int nums = [1, 2, 3, 4, 5]
~ int premier = head(nums)        >.< 1
~ list int reste = tail(nums)     >.< [2, 3, 4, 5]
```

### Itérer sur les Listes

```uwu
~ list string fruits = ["pomme", "banane", "cerise"]
~ loop each fruit in fruits
~   show fruit
~   show "\n"
~ noloop
```

---

## Chaînes de Caractères

### Opérations de Base

```uwu
~ string s = "Bonjour, Monde !"
~ int longueur = len(s)
~ show "Longueur: "
~ show longueur
~ show "\n"
```

### Accès aux Caractères

```uwu
~ string s = "Bonjour"
~ char premier = s[0]   >.< 'B'
~ char dernier = s[6]   >.< 'r'
~ show premier
~ show "\n"
```

### Concaténation de Chaînes

```uwu
~ string a = "Bonjour"
~ string b = "Monde"
~ string c = a + ", " + b + " !"
~ show c  >.< Bonjour, Monde !
~ show "\n"
```

### Itérer sur les Caractères

```uwu
~ string mot = "Salut"
~ int i = 0
~ int longueur = len(mot)
~ loop if i < longueur
~   char c = mot[i]
~   show c
~   show " "
~   i += 1
~ noloop
~ show "\n"
>.< Sortie: S a l u t
```

### Caractère vers Entier

```uwu
~ char c = 'A'
~ int code = ord(c)   >.< 65
~ show code
~ show "\n"

~ int code2 = 66
~ char lettre = chr(code2)  >.< 'B'
~ show lettre
~ show "\n"
```

---

## Gestion de la Mémoire

### Allouer de la Mémoire

```uwu
~ pointew tab = mawwoc(10)  >.< Alloue 10 cellules
```

### Écrire en Mémoire

```uwu
~ pointew tab = mawwoc(5)
~ memwwite(tab, 0, 100)
~ memwwite(tab, 1, 200)
~ memwwite(tab, 2, 300)
~ memwwite(tab, 3, 400)
~ memwwite(tab, 4, 500)
```

### Lire depuis la Mémoire

```uwu
~ pointew tab = mawwoc(5)
~ memwwite(tab, 0, 42)
~ int valeur = memwead(tab, 0)
~ show valeur  >.< 42
~ show "\n"
```

### Libérer la Mémoire

```uwu
~ pointew tab = mawwoc(10)
~ >.< ... utiliser la mémoire ...
~ fwee(tab)
```

### Exemple Complet de Mémoire

```uwu
fun somme_tableau pointew tab, int taille -> int
~ int total = 0
~ loop i from 0 to taille
~   int val = memwead(tab, i)
~   total += val
~ noloop
~ push total
nofun

fun main nothing -> int
~ int taille = 5
~ pointew nombres = mawwoc(taille)
~
~ >.< Initialiser avec des valeurs
~ loop i from 0 to taille
~   memwwite(nombres, i, i * 10)
~ noloop
~
~ >.< Calculer la somme
~ int total = somme_tableau(nombres, taille)
~ show "Somme: "
~ show total
~ show "\n"
~
~ >.< Nettoyer
~ fwee(nombres)
~ push 0
nofun

~ main()
```

---

## Arguments en Ligne de Commande

### Accéder aux Arguments

```uwu
fun main nothing -> int
~ show "Nombre d'arguments: "
~ show argc
~ show "\n"
~
~ if argc > 0
~   show "Premier argument: "
~   show argv[0]
~   show "\n"
~ noif
~
~ push 0
nofun

~ main()
```

### Traiter Tous les Arguments

```uwu
fun main nothing -> int
~ show "Arguments:\n"
~ loop i from 0 to argc
~   show "  ["
~   show i
~   show "] = "
~   show argv[i]
~   show "\n"
~ noloop
~ push 0
nofun

~ main()
```

### Utilisation avec Validation

```uwu
fun afficher_usage nothing -> nothing
~ show "Usage: programme <nom> <age>\n"
~ show "  nom: Votre nom (chaîne)\n"
~ show "  age: Votre âge (nombre)\n"
nofun

fun main nothing -> int
~ if argc < 2
~   afficher_usage()
~   push 84
~ else
~   string nom = argv[0]
~   string age_str = argv[1]
~   int age = toint(age_str)
~   show "Bonjour {nom}, tu as {age} ans !\n"
~   push 0
~ noif
nofun

~ main()
```

---

## Programmes Complets

### FizzBuzz

```uwu
fun fizzbuzz int n -> nothing
~ loop i from 1 to n + 1
~   bool div3 = i % 3 == 0
~   bool div5 = i % 5 == 0
~   if div3 && div5
~     show "FizzBuzz"
~   elif div3
~     show "Fizz"
~   elif div5
~     show "Buzz"
~   else
~     show i
~   noif
~   show "\n"
~ noloop
nofun

~ fizzbuzz(20)
```

### Fibonacci

```uwu
fun fibonacci int n -> int
~ if n <= 1
~   push n
~ else
~   int a = fibonacci(n - 1)
~   int b = fibonacci(n - 2)
~   push a + b
~ noif
nofun

~ loop i from 0 to 15
~   int fib = fibonacci(i)
~   show "fib("
~   show i
~   show ") = "
~   show fib
~   show "\n"
~ noloop
```

### Tri à Bulles

```uwu
fun tri_bulles pointew tab, int taille -> nothing
~ loop i from 0 to taille
~   loop j from 0 to taille - i - 1
~     int a = memwead(tab, j)
~     int b = memwead(tab, j + 1)
~     if a > b
~       memwwite(tab, j, b)
~       memwwite(tab, j + 1, a)
~     noif
~   noloop
~ noloop
nofun

fun afficher_tableau pointew tab, int taille -> nothing
~ show "["
~ loop i from 0 to taille
~   int val = memwead(tab, i)
~   show val
~   if i < taille - 1
~     show ", "
~   noif
~ noloop
~ show "]\n"
nofun

fun main nothing -> int
~ int taille = 8
~ pointew tab = mawwoc(taille)
~
~ >.< Initialiser avec des valeurs non triées
~ memwwite(tab, 0, 64)
~ memwwite(tab, 1, 34)
~ memwwite(tab, 2, 25)
~ memwwite(tab, 3, 12)
~ memwwite(tab, 4, 22)
~ memwwite(tab, 5, 11)
~ memwwite(tab, 6, 90)
~ memwwite(tab, 7, 42)
~
~ show "Avant: "
~ afficher_tableau(tab, taille)
~
~ tri_bulles(tab, taille)
~
~ show "Après:  "
~ afficher_tableau(tab, taille)
~
~ fwee(tab)
~ push 0
nofun

~ main()
```

### Recherche Binaire

```uwu
fun recherche_binaire pointew tab, int taille, int cible -> int
~ int gauche = 0
~ int droite = taille - 1
~ int resultat = -1
~
~ loop if gauche <= droite
~   int milieu = (gauche + droite) / 2
~   int val = memwead(tab, milieu)
~   if val == cible
~     resultat = milieu
~     gauche = droite + 1  >.< Sortir de la boucle
~   elif val < cible
~     gauche = milieu + 1
~   else
~     droite = milieu - 1
~   noif
~ noloop
~
~ push resultat
nofun

fun main nothing -> int
~ int taille = 10
~ pointew tab = mawwoc(taille)
~
~ >.< Tableau trié: [10, 20, 30, 40, 50, 60, 70, 80, 90, 100]
~ loop i from 0 to taille
~   memwwite(tab, i, (i + 1) * 10)
~ noloop
~
~ int cible = 50
~ int index = recherche_binaire(tab, taille, cible)
~
~ if index >= 0
~   show "Trouvé "
~   show cible
~   show " à l'index "
~   show index
~   show "\n"
~ else
~   show "Non trouvé\n"
~ noif
~
~ fwee(tab)
~ push 0
nofun

~ main()
```

### Compteur de Mots

```uwu
fun compter_mots string texte -> int
~ int compte = 0
~ bool dans_mot = false
~ int i = 0
~ int longueur = len(texte)
~
~ loop if i < longueur
~   char c = texte[i]
~   bool est_espace = c == ' ' || c == '\n' || c == '\t'
~   if est_espace
~     if dans_mot
~       compte += 1
~       dans_mot = false
~     noif
~   else
~     dans_mot = true
~   noif
~   i += 1
~ noloop
~
~ if dans_mot
~   compte += 1
~ noif
~
~ push compte
nofun

fun main nothing -> int
~ if argc < 1
~   show "Usage: programme <texte>\n"
~   push 84
~ else
~   string texte = argv[0]
~   int mots = compter_mots(texte)
~   show "Nombre de mots: "
~   show mots
~   show "\n"
~   push 0
~ noif
nofun

~ main()
```

---

## Exécuter les Exemples

```bash
# Exécuter un exemple simple
./glados examples/bonjour.uwu

# Exécuter avec des arguments
./glados examples/compteur_mots.uwu "Ceci est une phrase de test"

# Compiler et exécuter
./glados -c examples/fibonacci.uwu -o fibonacci.gbc
./glados fibonacci.gbc

# Compiler en natif
./glados --native examples/fizzbuzz.uwu -o fizzbuzz
./fizzbuzz
```
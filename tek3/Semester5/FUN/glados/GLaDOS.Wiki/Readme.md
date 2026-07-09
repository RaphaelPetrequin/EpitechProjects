# GLaDOS

  

[English](#english) | [Français](#français)

  
  

## English

  

GLaDOS is a Haskell project implementing a custom programming language with its own syntax (non-S-expressions).

  

The project features a complete compilation pipeline: from source code (`.uwu` files) to bytecode (`.owo` and `.gbc` files), with support for native x86_64 code generation, a Virtual Machine, and an interactive REPL.

  

---

  

## Compilation

  

Using Makefile:

  

```bash

make

```

  

or:

  

```bash

make re

```

  

---

  

## Execution

  

### Run a source file directly

  

```bash

./glados program.uwu

```

  

### Interactive REPL

  

```bash

./glados

```

  

### Compile to bytecode

  

```bash

./glados compile program.uwu -o program.owo

```

  

### Link bytecode files

  

```bash

./glados link file1.owo file2.owo -o program.gbc

```

  

### Compile and link in one step

  

```bash

./glados build main.uwu lib.uwu -o program.gbc

```

  

### Compile to native x86_64 executable

  

```bash

./glados native program.uwu -o myprogram

  

./myprogram

```

  

### Execute bytecode

  

```bash

./glados exec program.gbc

```

  

### Disassemble bytecode

  

```bash

./glados disasm program.gbc

```

  

---

  

## Language Overview

  

GLaDOS implements a custom language with the `.uwu` file extension. The language features:

  

- **Typed variables and functions**: `int`, `float`, `bool`, `char`, `string`, `list`, `nothing`

- **Function definitions**: `fun name type param1, type param2 -> returnType ... nofun`

- **Statements prefixed with `~`**: `~ int x = 42`

- **Control flow**: `if/elif/else`, `loop` (for, while, foreach)

- **Operators**: Arithmetic (`+`, `-`, `*`, `/`, `%`), Comparison (`==`, `!=`, `<`, `>`, `<=`, `>=`), Logical (`&&`, `||`, `!`)

- **Comments**: Single-line `>.< comment` and multi-line `<.< comment >.>`

- **Imports**: `bring function1, function2 from module.uwu`

  

---

  

## Examples

  

### Example 1: Simple arithmetic

  

**Content of `test.uwu`:**

  

```uwu

fun add int a, int b -> int

~ int result = a + b

~ push result

nofun

  

~ int sum = add(21, 21)

~ show sum

```

  

**Command:**

  

```bash

./glados test.uwu

```

  

**Expected output:**

  

```

42

```

  

---

  

### Example 1 (Alternative): Direct execution

  

**Content of `simple.uwu`:**

  

```uwu

~ int x = 21

~ int result = x * 2

~ show result

```

  

**Command:**

  

```bash

./glados simple.uwu

```

  

**Expected output:**

  

```

42

```

  

---

  

### Example 2: For loop

  

**Content of `loop.uwu`:**

  

```uwu

fun factorial int n -> int

~ int result = 1

~ loop i from 1 to n

~ result = result * i

~ noloop

~ push result

nofun

  

~ int fact5 = factorial(5)

~ show fact5

```

  

**Command:**

  

```bash

./glados loop.uwu

```

  

**Expected output:**

  

```

120

```

  

---

  

### Example 3: While loop and conditionals

  

**Content of `while.uwu`:**

  

```uwu

fun countdown int n -> nothing

~ loop if n > 0

~ show n

~ n = n - 1

~ noloop

nofun

  

~ countdown(5)

```

  

**Command:**

  

```bash

./glados while.uwu

```

  

**Expected output:**

  

```

5

4

3

2

1

```

  

---

  

### Example 4: Multiple conditionals (if/elif/else)

  

**Content of `conditional.uwu`:**

  

```uwu

fun categorize int n -> nothing

~ if n < 0

~ show "negative"

~ elif n == 0

~ show "zero"

~ else

~ show "positive"

~ noif

nofun

  

~ categorize(-5)

~ categorize(0)

~ categorize(10)

```

  

**Command:**

  

```bash

./glados conditional.uwu

```

  

**Expected output:**

  

```

negative

zero

positive

```

  

---

  

## File Types

  

- **`.uwu`** - Source files (UwU language)

- **`.owo`** - Compiled bytecode (object files)

- **`.gbc`** - Linked bytecode (executable format)

  

---

  

## Testing

  

Run the test suite:

  

```bash

make tests_run

```

  

Or with coverage:

  

```bash

make run_tests

make generate_report

```

  

---

  

## Documentation

  

For detailed information, see:

  

- **[Grammar](/EN/Grammar)** - How the uwu language is syntaxed

- **[Technical Documentation](/EN/Technical-documentation)** - All the technical documentations

- **[Test Suite Documentation](/EN/Test-Suite-Documentation)** - All the test suite documentations

  

---

---

  

## Français

  
  

GLaDOS est un projet Haskell implémentant un langage de programmation personnalisé avec sa propre syntaxe (non S-expressions).

  
  

Le projet propose une chaîne de compilation complète : du code source (fichiers `.uwu`) au bytecode (fichiers `.owo` et `.gbc`), avec prise en charge de la génération de code natif x86_64, d'une machine virtuelle et d'un REPL interactif.

  
  

---

  
  

## Compilation

  
  

Avec le Makefile :

  
  

```bash

make

```

  
  

ou :

  
  

```bash

make re

```

  
  

---

  
  

## Exécution

  
  

### Lancer un fichier source directement

  
  

```bash

./glados program.uwu

```

  
  

### REPL interactif

  
  

```bash

./glados

```

  
  

### Compiler en bytecode

  
  

```bash

./glados compile program.uwu -o program.owo

```

  
  

### Lier des fichiers bytecode

  
  

```bash

./glados link file1.owo file2.owo -o program.gbc

```

  
  

### Compiler et lier en une étape

  
  

```bash

./glados build main.uwu lib.uwu -o program.gbc

```

  
  

### Compiler en exécutable natif x86_64

  
  

```bash

./glados native program.uwu -o myprogram

  

./myprogram

```

  
  

### Exécuter du bytecode

  
  

```bash

./glados exec program.gbc

```

  
  

### Désassembler le bytecode

  
  

```bash

./glados disasm program.gbc

```

  
  

---

  
  

## Aperçu du langage

  
  

GLaDOS implémente un langage personnalisé avec l'extension `.uwu`. Le langage propose :

  
  

- **Variables et fonctions typées** : `int`, `float`, `bool`, `char`, `string`, `list`, `nothing`

  

- **Définitions de fonctions** : `fun name type param1, type param2 -> returnType ... nofun`

  

- **Instructions préfixées par `~`** : `~ int x = 42`

  

- **Contrôles de flux** : `if/elif/else`, `loop` (for, while, foreach)

  

- **Opérateurs** : Arithmétiques (`+`, `-`, `*`, `/`, `%`), Comparaison (`==`, `!=`, `<`, `>`, `<=`, `>=`), Logiques (`&&`, `||`, `!`)

  

- **Commentaires** : monoligne `>.< comment` et multilignes `<.< comment >.>`

  

- **Imports** : `bring function1, function2 from module.uwu`

  
  

---

  
  

## Exemples

  
  

### Exemple 1 : Arithmétique simple

  
  

**Contenu de `test.uwu` :**

  
  

```uwu

fun add int a, int b -> int

  

~ int result = a + b

  

~ push result

  

nofun

  
  

~ int sum = add(21, 21)

  

~ show sum

  

```

  
  

**Commande :**

  
  

```bash

./glados test.uwu

```

  
  

**Sortie attendue :**

  
  

```

42

```

  
  

---

  
  

### Exemple 1 (Alternative) : Exécution directe

  
  

**Contenu de `simple.uwu` :**

  
  

```uwu

~ int x = 21

  

~ int result = x * 2

  

~ show result

  

```

  
  

**Commande :**

  
  

```bash

./glados simple.uwu

```

  
  

**Sortie attendue :**

  
  

```

42

```

  
  

---

  
  

### Exemple 2 : Boucle for

  
  

**Contenu de `loop.uwu` :**

  
  

```uwu

fun factorial int n -> int

  

~ int result = 1

  

~ loop i from 1 to n

  

~ result = result * i

  

~ noloop

  

~ push result

  

nofun

  
  

~ int fact5 = factorial(5)

  

~ show fact5

  

```

  
  

**Commande :**

  
  

```bash

./glados loop.uwu

```

  
  

**Sortie attendue :**

  
  

```

120

```

  
  

---

  
  

### Exemple 3 : Boucle while et conditionnelles

  
  

**Contenu de `while.uwu` :**

  
  

```uwu

fun countdown int n -> nothing

  

~ loop if n > 0

  

~ show n

  

~ n = n - 1

  

~ noloop

  

nofun

  
  

~ countdown(5)

  

```

  
  

**Commande :**

  
  

```bash

./glados while.uwu

```

  
  

**Sortie attendue :**

  
  

```

5

  

4

  

3

  

2

  

1

```

  
  

---

  
  

### Exemple 4 : Conditionnelles multiples (if/elif/else)

  
  

**Contenu de `conditional.uwu` :**

  
  

```uwu

fun categorize int n -> nothing

  

~ if n < 0

  

~ show "negative"

  

~ elif n == 0

  

~ show "zero"

  

~ else

  

~ show "positive"

  

~ noif

  

nofun

  
  

~ categorize(-5)

  

~ categorize(0)

  

~ categorize(10)

  

```

  
  

**Commande :**

  
  

```bash

./glados conditional.uwu

```

  
  

**Sortie attendue :**

  
  

```

negative

  

zero

  

positive

```

  
  

---

  
  

## Types de fichiers

  
  

- **`.uwu`** - Fichiers source (langage UwU)

  

- **`.owo`** - Bytecode compilé (fichiers objet)

  

- **`.gbc`** - Bytecode lié (format exécutable)

 
---

  
  

## Tests

  
  

Lancer la suite de tests :

  
  

```bash

make tests_run

```

  
  

Ou avec couverture :

  
  

```bash

make run_tests

  

make generate_report

```
  

---

  
  

## Documentation

  
  

Pour plus d'informations, voir :

  

- **[Grammaire](/FR/Grammaire)** - Comment le langage uwu est syntaxé

- **[Documentation Technique](/FR/Documentation-technique)** - All the technical documentations

- **[Test Suite Documentation](/EN/Test-Suite-Documentation)** - All the test suite documentations

  
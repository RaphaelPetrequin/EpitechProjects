# Compilation
  
Ce document décrit le processus de compilation du langage GLaDOS, de la source (`.uwu`) au bytecode exécutable (`.gbc`) et au code natif.  
  
---  
  
## Vue d'ensemble  
  
Le processus de compilation GLaDOS suit les étapes suivantes :  
  
```  
Source (.uwu) → Parser → AST → Compiler → Bytecode (.owo/.gbc) → VM
                                                                 ↓
                                                        Native Code Generator
                                                                 ↓
                                                        Native Binary (x86_64)
```  
  
---  
  
## 1. Parsing (Analyse syntaxique)  
  
**Fichier principal :** `src/Parser.hs`  
  
### Étapes  
  
1. **Lecture du source** : Le fichier `.uwu` est lu et analysé caractère par caractère  
2. **Tokenisation** : Les caractères sont groupés en tokens (identifiants, opérateurs, littéraux, etc.)  
3. **Analyse syntaxique** : Les tokens sont organisés en arbre de syntaxe abstraite (AST) selon la grammaire  
4. **Gestion des erreurs** : Les erreurs de syntaxe sont détectées avec position (ligne, colonne)  
  
### Résultat  
  
L'analyse produit une structure AST (`AST.hs`) contenant :  
- **Imports** : Déclarations `bring ... from ...`  
- **Functions** : Définitions de fonctions avec paramètres typés  
- **Statements** : Instructions du programme  
  
### Exemple  
  
Source :  
```uwu  
fun add int a, int b -> int  
~ int result = a + b  
~ push result  
nofun  
```  
  
AST produit :  
- `Function` avec nom "add", paramètres `[Param TInt "a", Param TInt "b"]`, type de retour `TInt`  
- Corps : `[SAssign TInt "result" (EBinOp OAdd (EVar "a") (EVar "b")), SPush (EVar "result")]`  
  
---  
  
## 2. Compilation vers bytecode  
  
**Fichiers principaux :** `src/Compiler/Compiler.hs`, `src/Compiler/Expr.hs`, `src/Compiler/Stmt.hs`  
  
### Architecture  
  
Le compilateur transforme l'AST en instructions pour la Virtual Machine (VM). Il utilise deux approches :  
  
1. **Compilateur VM direct** : `compileStmtVM`, `compileExprVM`, `compileFunctionVM`  
   - Compile directement AST → Instructions VM  
   - Utilisé pour l'exécution directe  
  
2. **Compilateur avec environnement** : `compileExprHL`, `compileStmtHL`  
   - Gère les scopes et les variables locales  
   - Utilisé pour la compilation avancée  
  
### Instructions VM  
  
Les instructions VM (`VM.Type.Instruction`) incluent :  
  
- **Empilement** : `IPush Value`, `IPushArg Int`, `IPushVar String`  
- **Variables** : `ISetVar String`  
- **Contrôle** : `ICall`, `ICallFunc String`, `IRet`, `IJump Int`, `IJumpIfFalse Int`  
- **Opérations** : Les opérateurs sont représentés comme `VOp Operator` puis `ICall`  
- **Spéciales** : `IPrint`, `IIndex`, `IBuildList Int`, `IGetLen`, `IToString`  
  
### Processus de compilation  
  
#### Compilation d'expressions  
  
```haskell  
EInt n          → [IPush (VInt n)]  
EBool b         → [IPush (VBool b)]  
EVar name       → [IPushVar name] ou [IPushArg idx]  
EBinOp op l r   → compile(r) ++ compile(l) ++ [IPush (VOp op), ICall]  
ECall name args → compile(args) ++ [ICallFunc name]  
EList exprs     → compile(exprs) ++ [IBuildList (length exprs)]  
```  
  
#### Compilation de statements  
  
```haskell  
SAssign type name expr → compile(expr) ++ [ISetVar name]  
SPush expr             → compile(expr)  
SShow expr             → compile(expr) ++ [IPrint]  
SIf cond then else     → compile(cond) ++ [IJumpIfFalse skip] ++ compile(then) ++ ...  
SLoopWhile cond body   → [LABEL start] ++ compile(cond) ++ [IJumpIfFalse end] ++ compile(body) ++ [IJump start]  
```  
  
#### Compilation de fonctions  
  
Une fonction est compilée en :  
1. Collecte des paramètres dans l'environnement  
2. Compilation du corps de la fonction  
3. Création d'une valeur `VFunc [String] [Instruction]` (noms de paramètres + instructions)  
  
### Exemple de compilation  
  
Source :  
```uwu  
fun add int a, int b -> int  
~ push a + b  
nofun  
```  
  
Bytecode produit :  
```haskell  
VFunc ["a", "b"] [
  IPushArg 1,      -- b
  IPushArg 0,      -- a
  IPush (VOp OAdd),
  ICall,
  IRet
]
```  
  
---  
  
## 3. Sérialisation bytecode  
  
**Fichiers principaux :** `src/Binary/Serialize.hs`, `src/Binary/Deserialize.hs`  
  
### Format binaire  
  
Le format bytecode (`.owo` et `.gbc`) utilise la bibliothèque `binary` de Haskell pour la sérialisation.  
  
Structure du fichier :  
```  
Magic Number (4 bytes)      -- Identifiant du format  
Version (1 byte)            -- Version du format  
Functions Count (4 bytes)   -- Nombre de fonctions  
Functions []                -- Sérialisation des fonctions  
Instructions Count (4 bytes)-- Nombre d'instructions  
Instructions []             -- Sérialisation des instructions  
Imports Count (4 bytes)     -- Nombre d'imports (si applicable)  
Imports []                  -- Sérialisation des imports  
```  
  
### Types sérialisés  
  
- **Value** : Tags pour chaque type (`VInt`, `VFloat`, `VBool`, `VChar`, `VString`, `VList`, `VFunc`, `VOp`, `VNothing`)  
- **Instruction** : Tags pour chaque instruction  
- **Environment** : Map de String → Value sérialisée  
- **BinaryImport** : Import spécifique ou import all  
  
### Exemple  
  
```bash  
glados compile program.uwu -o program.owo
```  
  
Produit un fichier binaire `program.owo` contenant les fonctions et instructions sérialisées.  
  
---  
  
## 4. Linking (Édition de liens)  
  
**Fichier principal :** `src/Linker/Linker.hs`  
  
### Processus  
  
Le linker combine plusieurs fichiers bytecode (`.owo`) en un exécutable unique (`.gbc`) :  
  
1. **Chargement** : Chaque fichier `.owo` est désérialisé  
2. **Fusion d'environnements** : Les fonctions de tous les fichiers sont fusionnées  
3. **Validation** :  
   - Vérification de l'absence de fonctions dupliquées  
   - Vérification de la présence d'une fonction `main`  
   - Résolution des imports déclarés  
4. **Génération du point d'entrée** : Création d'une instruction `ICallFunc "main"`  
  
### Résolution des imports  
  
Le linker supporte deux types d'imports :  
  
- **Import spécifique** : `bring func1, func2 from module.uwu`  
  - Importe uniquement les fonctions spécifiées  
  - Erreur si une fonction n'existe pas dans le module source  
  
- **Import all** : `bring * from module.uwu`  
  - Importe toutes les fonctions du module  
  - Utilisé pour les bibliothèques  
  
### Exemple  
  
```bash  
glados compile main.uwu -o main.owoglados compile lib.uwu -o lib.owoglados link main.owo lib.owo
-o program.gbc
```  
  
Le fichier `program.gbc` contient toutes les fonctions de `main.uwu` et `lib.uwu`, avec un point d'entrée appelant `main()`.  
  
---  
  
## 5. Exécution par la VM  
  
**Fichiers principaux :** `src/VM/Exec.hs`, `src/VM/Integration.hs`  
  
### Architecture de la VM  
  
La VM est une machine à pile (stack-based) :  
  
- **Stack** : Pile de valeurs (`Value`)  
- **Environment** : Environnement de variables (Map String → Value)  
- **Instructions** : Liste d'instructions à exécuter  
- **Outputs** : Sorties accumulées (valeurs affichées)  
  
### Cycle d'exécution  
  
```  
1. Lire l'instruction à l'index courant
2. Exécuter l'instruction :
   - IPush v        → Empiler v sur la stack
   - IPushVar name  → Empiler la variable depuis l'environnement
   - ISetVar name   → Dépiler et stocker dans l'environnement
   - ICall          → Dépiler opérateur/fonction, dépiler arguments, exécuter
   - IJump n        → Avancer de n instructions
   - IJumpIfFalse n → Si top de stack est false, sauter de n instructions
   - IPrint         → Dépiler et ajouter aux outputs
   - ...
3. Passer à l'instruction suivante
4. Répéter jusqu'à la fin
```  
  
### Gestion des erreurs runtime  
  
La VM détecte et signale :  
- Division par zéro  
- Index hors limites (listes, chaînes)  
- Variables non définies  
- Types incompatibles  
- Stack underflow  
  
### Builtins  
  
La VM fournit des fonctions built-in (`VM.Builtins`) :  
- Opérateurs arithmétiques (`+`, `-`, `*`, `/`, `%`)  
- Opérateurs de comparaison (`<`, `>`, `<=`, `>=`, `==`, `!=`)  
- Opérateurs logiques (`&&`, `||`, `!`)  
- Opérations sur listes et chaînes  
  
---  
  
## 6. Compilation vers code natif  
  
**Fichiers principaux :** `src/Native/Native.hs`, `src/Native/X86_64.hs`, `src/Native/ELF.hs`  
  
### Processus  
  
La compilation native génère un exécutable x86_64 Linux :  
  
1. **Compilation VM** : Génération du bytecode comme d'habitude  
2. **Génération d'assembly** : Transformation des instructions VM en assembly x86_64  
3. **Émission ELF** : Création d'un fichier objet ELF  
4. **Linking** : Utilisation de `ld` (linker système) pour créer l'exécutable  
  
### Instructions x86_64 générées  
  
- **Arithmétique** : `ADD`, `SUB`, `IMUL`, `IDIV`  
- **Comparaisons** : `CMP`, `TEST`, `SET*` (SETE, SETL, etc.)  
- **Branchements** : `JMP`, `JE`, `JNE`, `CALL`, `RET`  
- **Stack** : `PUSH`, `POP`  
- **Mémoire** : `MOV`, `LEA`  
  
### Format ELF  
  
Le compilateur génère un exécutable ELF 64-bit avec :  
- En-tête ELF standard  
- Section `.text` : Code machine  
- Section `.data` : Données statiques  
- Symboles pour les fonctions  
- Point d'entrée `_start`  
  
### Exemple  
  
```bash  
glados native program.uwu -o myprogram./myprogram  
```  
  
Produit un exécutable natif indépendant qui peut être exécuté directement.  
  
---  
  
## 7. Disassembleur  
  
**Fichier principal :** `app/CLI.hs` (fonction `disassembleFile`)  
  
Le disassembleur convertit le bytecode binaire en représentation textuelle lisible :  
  
```  
; GLaDOS Bytecode Disassembly: program.gbc
; ================================================

; Functions:
.function add (a b)
    0: PUSHARG 1
    1: PUSHARG 0
    2: PUSH +
    3: CALL
    4: RET

; Main program:
    0: CALLFUNC main
```  
  
---  
  
## Flux complet  
  
### Exécution directe  
  
```  
program.uwu → Parser → AST → Compiler → VM Instructions → Execution → Output  
```  
  
### Compilation et linking  
  
```  
program1.uwu → Parser → AST → Compiler → program1.owo
program2.uwu → Parser → AST → Compiler → program2.owo
                                    ↓
                            Linker → program.gbc
                                    ↓
                            VM → Execution
```  
  
### Compilation native  
  
```  
program.uwu → Parser → AST → Compiler → VM Instructions
                                              ↓
                                    Native Code Generator
                                              ↓
                                    Assembly x86_64
                                              ↓
                                    ELF Generator
                                              ↓
                                    Native Binary
```  
  
---  
  
## Optimisations (futures)  
  
Actuellement, le compilateur ne fait pas d'optimisations. Des améliorations possibles :  
  
- **Constant folding** : Évaluer les expressions constantes à la compilation  
- **Dead code elimination** : Supprimer le code inatteignable  
- **Tail call optimization (TCO)** : Optimiser les appels récursifs en queue  
- **Register allocation** : Pour la compilation native  
- **Inlining** : Inline de petites fonctions  
  
---  
  
## Conclusion  
  
Le processus de compilation GLaDOS suit une architecture modulaire :  
  
1. **Parser** : Source → AST  
2. **Compiler** : AST → Bytecode  
3. **Binary** : Bytecode → Format binaire  
4. **Linker** : Multiples bytecodes → Exécutable  
5. **VM** : Bytecode → Exécution  
6. **Native** : Bytecode → Code natif (optionnel)  
  
Cette architecture permet une flexibilité maximale et facilite l'extension du langage.
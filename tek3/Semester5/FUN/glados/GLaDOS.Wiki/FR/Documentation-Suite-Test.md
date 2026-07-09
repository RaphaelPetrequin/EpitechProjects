# Documentation de la suite de tests GLaDOS

  

Ce document fournit un aperçu complet de toutes les suites de tests du projet GLaDOS. Chaque fichier de test est listé avec son objectif, les zones couvertes et l'importance des tests.

  

---

  

## Vue d'ensemble des suites de tests

  

| Module | Fichier | Lignes | Tests | Objectif |
|--------|--------:|------:|------:|---------|
| AST | ASTSpec.hs | 529 | 122 | Tester les types d'arbre de syntaxe abstraite (AST) |
| Parser | ParserSpec.hs | 667 | 88 | Tester le lexer/parser pour toutes les règles de syntaxe |
| Compiler | CompilerSpec.hs | 1181 | 182 | Tester la compilation AST → bytecode VM |
| VM Executor | VMSpec.hs | 328 | 54 | Tester l'exécution des instructions de la VM |
| VM Types | VMTypeSpec.hs | 348 | 99 | Tester les instances Eq/Show des types VM |
| Binary | BinarySpec.hs | 420 | 76 | Tester la sérialisation du bytecode |
| Linker | LinkerSpec.hs | 241 | 22 | Tester l'édition de liens multi-fichiers |
| Memory | MemorySpec.hs | 539 | 80 | Tester l'allocation/désallocation du heap |
| Native | NativeSpec.hs | 701 | 150 | Tester la génération de code x86-64 |
| UwUgrind | UwUgrindSpec.hs | 302 | 54 | Tester les outils de profilage/débogage |
| Util.List | UtilListSpec.hs | 93 | 14 | Tester les utilitaires de listes |
| Util.String | UtilStringSpec.hs | 191 | 31 | Tester les utilitaires de chaînes |
| VM.Builtins | VMBuiltinsSpec.hs | 71 | 9 | Tester les fonctions builtin |
| VM.Integration | VMIntegrationSpec.hs | 19 | 1 | Tester le pipeline Parser → VM |
| Version | VersionSpec.hs | 129 | 27 | Tester la gestion des versions |

  

**Total : 5 806 lignes de tests, 909 cas de test**

  

---

  

## Documentation détaillée des tests

  

### 1. ASTSpec.hs — Tests de l'arbre de syntaxe abstraite

  

**Fichier :** `test/ASTSpec.hs` (529 lignes, 122 cas de test)

  

**Source :** `src/AST.hs`

  

**Objectif :**

  

Tester les types AST qui représentent la structure du code source GLaDOS. Vérifie que tous les constructeurs peuvent être construits correctement et comparés pour l'égalité.

  

**Couverture :**

  

- **Types** : TInt, TFloat, TBool, TChar, TString, TNothing, TList

- **Expr** : EInt, EFloat, EBool, EChar, EString, EVar, EBinOp, EUnaryOp, ECall, EList, EIndex, EStringParts

- **Stmt** : SExpr, SPush, SAssign, SCompoundAssign, SIf, SLoopFor, SLoopWhile, SShow, SStop, SSkip

- **Function** : Définitions de fonctions avec paramètres et corps

- **UnaryOp** : UNeg, UNot, UPostInc, UPostDec

- **CompoundOp** : OpPlusEq, OpMinusEq, OpMulEq, OpDivEq, OpModEq

- **Import** : ImportAll, ImportSpecific

- **Param** : Définitions de paramètres

  

**Pourquoi ces tests sont importants :**

  

1. Fondement du Parser — garantit que les types AST représentent correctement les constructions du langage

2. Sécurité de type — vérifie les instances Eq/Show utiles pour le débogage

3. Conformité à la grammaire — confirme que les règles BNF sont représentées

4. Entrée du compilateur — l'AST est l'entrée critique pour le compilateur

  

**Qualité des tests :**

  

- Construction de base de chaque type

- Comportement des instances Eq (égalité/inégalité)

- Instance Show pour une représentation chaîne correcte

- Cas limites et combinaisons

  

---

  

### 2. ParserSpec.hs — Tests du parser

  

**Fichier :** `test/ParserSpec.hs` (667 lignes, 88 cas de test)

  

**Source :** `src/Parser.hs`

  

**Objectif :**

  

Tester le parser qui transforme des chaînes source GLaDOS en AST. Vérifie que le lexer et le parser gèrent toutes les règles syntaxiques définies par la grammaire BNF.

  

**Couverture :**

  

- Types de base, définitions de fonctions, instructions, expressions, littéraux

- Opérateurs avec priorités correctes

- Commentaires (monolignes et multilignes)

- Imports (spécifiques et wildcard)

- Gestion d'erreurs de syntaxe

  

**Pourquoi ces tests sont importants :**

  

1. Pont entre texte et AST — lien critique vers la forme compilable

2. Détection d'erreurs — signale les erreurs de syntaxe tôt

3. Priorité des opérateurs — doit correspondre exactement à la spécification

4. Gestion des espaces/commentaires — robustesse du parser

  

**Qualité des tests :**

  

- Construits isolés et expressions complexes

- Cas d'erreur avec messages attendus

- Cas limites (listes vides, appels imbriqués)

  

---

  

### 3. CompilerSpec.hs — Tests du compilateur

  

**Fichier :** `test/CompilerSpec.hs` (1181 lignes, 182 cas de test)

  

**Source :** `src/Compiler/Compiler.hs`

  

**Objectif :**

  

Tester la compilation de l'AST en instructions de la VM. Vérifie que tous les constructs AST compilent en bytecode correct, avec séquences d'instructions et ordres d'opérandes corrects.

  

**Couverture :**

  

- Compilation d'expressions et d'instructions, conversion d'opérateurs, conversion de types, séquences d'instructions

- Contrôle de flux (sauts conditionnels, boucles)

- Compilation de fonctions et gestion des portées

  

**Pourquoi ces tests sont importants :**

  

1. Exactitude de l'exécution — l'ordre des opérandes est CRUCIAL

2. Ordonnancement des instructions — doit être exact pour fonctionner

3. Système de types — conversions au bon endroit

4. Correction du flux de contrôle — calculs des sauts précis

5. Gestion de la pile — push/pop selon les hypothèses de la VM

  

**Qualité des tests :**

  

- Vérification d'ordres d'instructions exacts

- Expressions imbriquées et cas limites

- Tests helpers pour vérifier la structure des instructions

  

---

  

### 4. VMSpec.hs — Tests de la machine virtuelle

  

**Fichier :** `test/VMSpec.hs` (328 lignes, 54 cas de test)

  

**Source :** `src/VM/Exec.hs`

  

**Objectif :**

  

Tester l'exécuteur VM qui interprète le bytecode. Vérifie que toutes les instructions VM s'exécutent correctement et produisent les résultats attendus pour différents types et opérations.

  

**Couverture :**

  

- Instructions de base, opérations arithmétiques, opérations chaîne/char, opérations sur listes

- Comparaisons, opérations booléennes, coercions de type, gestion d'erreurs (division par zéro)

- Appels de fonctions, IPrint, accès aux variables, IGetLen, IToString

  

**Pourquoi ces tests sont importants :**

  

1. Correction d'exécution — la VM réalise le comportement effectif du programme

2. Opérations de type — vérifier les règles de coercition

3. Gestion des erreurs runtime

4. Sécurité de la pile — éviter les crashes

5. Point d'intégration final avant l'utilisateur

  

**Qualité des tests :**

  

- Chaque instruction isolée

- Combinaisons d'instructions et cas d'erreur

- Conversions de types et cas limites

  

---

  

### 5. VMTypeSpec.hs — Tests des instances de types VM

  

**Fichier :** `test/VMTypeSpec.hs` (348 lignes, 99 cas de test)

  

**Source :** `src/VM/Type.hs`

  

**Objectif :**

  

Tester les instances Eq et Show pour tous les types VM. Ces instances sont fondamentales pour les comparaisons et le débogage.

  

**Couverture :**

  

- Égalité et affichage pour VInt, VFloat, VBool, VChar, VString, VList, VFunc, VOp, VNothing

- Instructions et opérateurs

  

**Pourquoi ces tests sont importants :**

  

1. Correctitude des classes de type — utilisées dans tout le framework de tests

2. Sémantique de comparaison — distinguer correctement les valeurs

3. Support au débogage — Show fournit des messages lisibles

  

**Qualité des tests :**

  

- Cas d'égalité/inégalité et sorties Show lisibles

  

---

  

### 6. BinarySpec.hs — Tests de sérialisation binaire

  

**Fichier :** `test/BinarySpec.hs` (420 lignes, 76 cas de test)

  

**Source :** `src/Binary/Binary.hs`

  

**Objectif :**

  

Tester la sérialisation/désérialisation du bytecode compilé. Vérifie que les programmes sérialisés peuvent être sauvegardés et rechargés sans perte.

  

**Couverture :**

  

- Sérialisation des valeurs, instructions, fonctions et environnements

- Intégrité et exécution identique après désérialisation

- Gestion d'erreurs sur bytecode corrompu

  

**Pourquoi ces tests sont importants :**

  

1. Persistance — sauvegarde des programmes compilés

2. Distribution — partager des binaires sans le source

3. Cache d'optimisation — éviter la recompilation

4. Intégrité des données

  

---

  

### 7. LinkerSpec.hs — Tests du linker

  

**Fichier :** `test/LinkerSpec.hs` (241 lignes, 22 cas de test)

  

**Source :** `src/Linker/Linker.hs`

  

**Objectif :**

  

Tester le linker qui combine plusieurs modules compilés en un seul exécutable. Vérifie la résolution d'import et l'absence de conflits.

  

**Couverture :**

  

- Fusion d'environnements, résolution d'import, détection de duplication, point d'entrée `main`

  

**Pourquoi ces tests sont importants :**

  

1. Support multi-fichiers et modularité

2. Résolution de noms correcte

3. Détection de dépendances circulaires

  

---

  

### 8. MemorySpec.hs — Tests de gestion mémoire

  

**Fichier :** `test/MemorySpec.hs` (539 lignes, 80 cas de test)

  

**Source :** `src/Memory/Memory.hs`

  

**Objectif :**

  

Tester le module mémoire pour l'allocation et la gestion du heap à l'exécution. Vérifie l'accès sûr, la libération et la gestion d'erreurs.

  

**Couverture :**

  

- Malloc/free, accès mémoire, détection hors-bornes, use-after-free, fuites de mémoire

  

**Pourquoi ces tests sont importants :**

  

1. Sécurité d'exécution

2. Correctitude des opérations mémoire

3. Gestion des ressources

  

---

  

### 9. NativeSpec.hs — Tests de génération de code natif

  

**Fichier :** `test/NativeSpec.hs` (701 lignes, 150 cas de test)

  

**Source :** `src/Native/Native.hs`

  

**Objectif :**

  

Tester la génération de code natif (x86-64) depuis le bytecode VM. Vérifie la traduction correcte en assembleur et le respect des conventions d'appel.

  

**Couverture :**

  

- Allocation de registres, traduction d'instructions, prologue/épilogue de fonctions, format ELF

  

**Pourquoi ces tests sont importants :**

  

1. Performances d'exécution

2. Distribution de binaires natifs

3. Conformité sémantique avec la VM

  

---

  

### 10. UwUgrindSpec.hs — Tests de profilage/débogage

  

**Fichier :** `test/UwUgrindSpec.hs` (302 lignes, 54 cas de test)

  

**Source :** `src/UwUgrind/UwUgrind.hs`

  

**Objectif :**

  

Tester l'outil UwUgrind (suivi d'allocations, rapports, détection de fuites). Vérifie la génération de rapports et le traçage des accès mémoire.

  

---

  

### 11. UtilListSpec.hs — Tests des utilitaires de listes

  

**Fichier :** `test/UtilListSpec.hs` (93 lignes, 14 cas de test)

  

**Source :** `src/Util/List.hs`

  

**Objectif :**

  

Tester les helpers de listes avec longueur cachée pour optimiser les opérations.

  

---

  

### 12. UtilStringSpec.hs — Tests des utilitaires de chaînes

  

**Fichier :** `test/UtilStringSpec.hs` (191 lignes, 31 cas de test)

  

**Source :** `src/Util/String.hs`

  

**Objectif :**

  

Tester les helpers de chaînes avec longueur cachée et opérations usuelles (concat, répétition, suppression).

  

---

  

### 13. VMBuiltinsSpec.hs — Tests des fonctions builtin

  

**Fichier :** `test/VMBuiltinsSpec.hs` (71 lignes, 9 cas de test)

  

**Source :** `src/VM/Builtins.hs`

  

**Objectif :**

  

Vérifier que l'environnement builtin contient les fonctions attendues et qu'elles s'exécutent correctement.

  

---

  

### 14. VMIntegrationSpec.hs — Tests d'intégration Parser→VM

  

**Fichier :** `test/VMIntegrationSpec.hs` (19 lignes, 1 cas de test)

  

**Source :** `src/VM/Integration.hs`

  

**Objectif :**

  

Tester l'enchaînement Parser → Compiler → VM pour l'exécution de programmes source complets.

  

---

  

### 15. VersionSpec.hs — Tests de gestion des versions

  

**Fichier :** `test/VersionSpec.hs` (129 lignes, 27 cas de test)

  

**Source :** `src/Version.hs`

  

**Objectif :**

  

Vérifier le chargement et l'accès aux informations de version (release.json, magic number, format version).

  

---

  

## Exécution des tests

  

### Lancer tous les tests

  

```bash

make tests_run

```

  

Les rapports de couverture sont générés dans :

  

```

test/coverage/hpc_index.html

```

  

---

  

## Objectifs de couverture

  

**Cible :** 80% de couverture de code global

  

**Statut actuel (06 janvier 2026) :**

  

- Définitions top-level : 80% (483/601) ✓ ATTEINT

- Alternatives : 66% (524/790)

- Expressions : 67% (5 137/7 587)

  

Statut par module (sélection) :

  

- Parser : 87% ✓

- Compiler : 67% (travaux en cours)

- VM.Exec : 78%

- Util.List : 100% ✓

- Util.String : 100% ✓

- Native.X86_64 : 78%

- UwUgrind.Types : 72%

  

---

  

## Ajout de nouveaux tests

  

1. **Créer ou mettre à jour un fichier Spec** dans `test/{Module}Spec.hs`.

2. **Importer** le spec dans `test/Spec.hs` et l'ajouter au describe principal.

3. **Documenter ici** : mettre à jour le tableau et ajouter une section.

4. **Lancer les tests** : `make tests_run`.

5. **Vérifier la couverture** : ouvrir `test/coverage/hpc_index.html`.

  

---

  

## Conventions de nommage des tests

  

- **Describe blocks** : Utiliser une hiérarchie claire, ex. `describe "Module - Feature"`.

- **Noms des tests** : Utiliser des phrases explicites en anglais (ex. "compiles integer literal correctly").

  

---

  

## Ressources

  

- HSpec : https://hspec.github.io/

- QuickCheck : https://hackage.haskell.org/package/QuickCheck

- HPC (coverage) : https://wiki.haskell.org/Haskell_Program_Coverage
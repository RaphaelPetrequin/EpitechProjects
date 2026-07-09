# Sécurité
  
Ce document décrit les aspects de sécurité du langage GLaDOS, les fonctionnalités implémentées, et une analyse comparative avec d'autres langages.  
  
---  
  
## Table des matières  
  
1. [Vue d'ensemble](#vue-densemble)  
2. [Revue des langages d'inspiration](#revue-des-langages-dinspiration)  
3. [Fonctionnalités de sécurité implémentées](#fonctionnalités-de-sécurité-implémentées)  
4. [Limitations et vulnérabilités potentielles](#limitations-et-vulnérabilités-potentielles)  
5. [Recommandations futures](#recommandations-futures)  
  
---  
  
## Vue d'ensemble  
  
GLaDOS est un langage de programmation typé statiquement qui vise à offrir une sécurité de base contre les erreurs de programmation courantes. Le langage implémente plusieurs mécanismes de sécurité au niveau runtime et compile-time.  
  
**Philosophie de sécurité :**  
- Détection et prévention des erreurs courantes (division par zéro, accès hors limites)  
- Typage statique pour éviter les erreurs de type  
- Gestion d'erreurs explicite avec codes d'erreur  
- Isolation des erreurs (arrêt propre avec code de sortie 84)  
  
---  
  
## Revue des langages d'inspiration  
  
### C/C++ (Langages non sûrs)  
  
**Problèmes de sécurité :**  
- **Dépassement de tampon (Buffer overflow)** : Accès mémoire hors limites non vérifiés  
- **Utilisation après libération (Use-after-free)** : Pointeurs invalides  
- **Division par zéro** : Comportement indéfini, crash système  
- **Typage faible** : Conversions implicites dangereuses  
- **Pas de vérification de limites** : Accès aux tableaux non vérifiés  
- **Gestion mémoire manuelle** : Fuites mémoire, double free  
  
**Leçons pour GLaDOS :**  
- Vérification systématique des limites  
- Gestion automatique de la mémoire (via Haskell)  
- Pas de pointeurs nus  
- Typage plus strict  
  
### Python (Langage interprété dynamique)  
  
**Points positifs :**  
- Vérification des limites des listes  
- Gestion automatique de la mémoire  
- Gestion d'exceptions robuste  
  
**Problèmes de sécurité :**  
- **Typage dynamique** : Erreurs de type détectées uniquement à l'exécution  
- **Performance** : Vérifications runtime coûteuses  
- **Pas de protection contre les dépassements d'entiers** : Entiers arbitrairement grands (pas un problème en soi, mais peut masquer des bugs)  
  
**Leçons pour GLaDOS :**  
- Typage statique (meilleure détection d'erreurs)  
- Vérifications runtime nécessaires mais contrôlées  
  
### Rust (Langage moderne avec sécurité mémoire)  
  
**Points positifs :**  
- **Système de propriété (ownership)** : Prévention des use-after-free et double free  
- **Vérifications au compile-time** : Beaucoup d'erreurs détectées avant l'exécution  
- **Pas de pointeurs nus par défaut** : Sécurité mémoire garantie  
- **Vérification des limites** : Avec panique contrôlée  
  
**Leçons pour GLaDOS :**  
- Système de typage strict  
- Vérifications systématiques  
  
### Haskell (Langage fonctionnel)  
  
**Points positifs :**  
- **Typage fort et inférence de types** : Sécurité de type garantie  
- **Immuabilité par défaut** : Réduction des effets de bord  
- **Pas de pointeurs nus** : Sécurité mémoire  
- **Gestion d'erreurs avec types** : `Either`, `Maybe` au lieu d'exceptions  
  
**Influence sur GLaDOS :**  
- GLaDOS est implémenté en Haskell, bénéficiant de sa sécurité mémoire  
- Utilisation de `Either` pour la gestion d'erreurs  
- Typage statique  
  
---  
  
## Fonctionnalités de sécurité implémentées  
  
### 1. Vérification des divisions par zéro  
  
**Implémentation :** `src/VM/Exec.hs`  
  
Le runtime vérifie systématiquement les divisions et modulos par zéro :  
  
```haskell  
applyOp ODiv (VInt _) (VInt 0) = Left "Runtime error: division by zero"  
applyOp OMod (VInt _) (VInt 0) = Left "Runtime error: modulo by zero"  
```  
  
**Comportement :**  
- Détection immédiate de la division par zéro  
- Arrêt propre du programme avec message d'erreur  
- Code de sortie 84 (conforme aux spécifications)  
  
**Exemple :**  
```uwu  
~ int result = 10 / 0  
```  
  
**Résultat :**  
```  
Runtime error: division by zero  
Exit code: 84  
```  
  
### 2. Vérification des limites (bounds checking)  
  
**Implémentation :** `src/VM/Exec.hs` - `indexString`, `indexList`  
  
Le runtime vérifie les indices lors de l'accès aux listes et chaînes :  
  
**Listes :**  
- Vérification que l'index est positif  
- Vérification que l'index est dans les limites (0 <= index < length)  
- Erreur explicite si hors limites  
  
**Chaînes :**  
- Même principe que pour les listes  
- Protection contre les accès mémoire invalides  
  
**Exemple :**  
```uwu  
~ list[int] items = [1, 2, 3]  
~ int value = items[10]  -- Index hors limites  
```  
  
**Résultat :**  
```  
Runtime error: index 10 out of bounds for list of length 3  
Exit code: 84  
```  
  
### 3. Typage statique  
  
**Implémentation :** `src/AST.hs`, `src/Parser.hs`  
  
Le langage utilise un système de typage statique :  
  
- **Types de base :** `int`, `float`, `bool`, `char`, `string`, `nothing`  
- **Types composés :** `list[Type]`  
- **Typage des fonctions :** Paramètres et retour typés  
  
**Avantages :**  
- Détection d'erreurs de type avant l'exécution (par le parser)  
- Pas de conversions implicites dangereuses  
- Clarté du code  
  
**Exemple :**  
```uwu  
fun add int a, int b -> int  
~ push a + b  
nofun  
```  
  
Le type est explicitement déclaré, évitant les confusions.  
  
### 4. Gestion des erreurs avec types  
  
**Implémentation :** `Either String` dans toute la VM  
  
Le système utilise `Either` de Haskell pour représenter les erreurs :  
  
```haskell  
execWithEnv :: ... -> Either String (Value, Environment, [Value])  
```  
  
**Avantages :**  
- Erreurs explicites dans le type  
- Pas d'exceptions non gérées  
- Propagation contrôlée des erreurs  
  
### 5. Vérification des variables non définies  
  
**Implémentation :** `src/VM/Exec.hs` - `IPushVar`  
  
Le runtime vérifie que les variables existent avant utilisation :  
  
```haskell  
IPushVar name ->
    case Map.lookup name curEnv of
        Just val -> step (idx + 1) (val : stk) curEnv outputs
        Nothing -> Left $ "Runtime error: undefined variable " ++ name
```  
  
**Comportement :**  
- Erreur explicite si variable non définie  
- Pas de valeurs indéterminées  
- Protection contre l'utilisation de variables non initialisées  
  
### 6. Vérification des arguments de fonction  
  
**Implémentation :** `src/VM/Exec.hs` - `IPushArg`  
  
Vérification que les indices d'arguments sont valides :  
  
```haskell  
IPushArg i ->
    if i < 0 || i >= length args
        then Left $ "Runtime error: invalid argument index " ++ show i
        else step (idx + 1) (args !! i : stk) curEnv outputs
```  
  
**Protection contre :**  
- Accès à des arguments inexistants  
- Indices négatifs  
- Dépassement de la liste d'arguments  
  
### 7. Validation du linking  
  
**Implémentation :** `src/Linker/Linker.hs`  
  
Le linker vérifie :  
  
- **Fonctions dupliquées :** Détection si une fonction est définie plusieurs fois  
- **Fonction main requise :** Vérification de la présence d'une fonction `main`  
- **Imports résolus :** Vérification que les fonctions importées existent  
  
**Exemple d'erreur de linking :**  
```  
Link error: Function 'foo' defined in both file1.owo and file2.owo  
```  
  
### 8. Gestion mémoire automatique  
  
**Avantage indirect :** GLaDOS est implémenté en Haskell  
  
Haskell utilise un garbage collector, offrant :  
  
- Pas de fuites mémoire (gestion automatique)  
- Pas de use-after-free (pas de pointeurs nus)  
- Pas de double free  
- Sécurité mémoire garantie  
  
### 9. Validation des opérations sur les types  
  
**Implémentation :** `src/VM/Exec.hs` - `applyOp`  
  
Vérification de la compatibilité des types lors des opérations :  
  
- Opérations arithmétiques : Promotion de types sécurisée (int → float)  
- Opérations logiques : Vérification que les opérandes sont des booléens  
- Opérations sur chaînes : Vérification des types appropriés  
  
**Exemple :**  
```haskell  
applyOp OAnd (VBool a) (VBool b) = Right (VBool (a && b))  
applyOp _ _ _ = Left "Runtime error: invalid operands for operator"  
```  
  
### 10. Vérification de la stack  
  
**Implémentation :** `src/VM/Exec.hs`  
  
Vérification que la stack contient suffisamment d'éléments :  
  
```haskell  
ICall ->
    case stack of
        (op : args) -> ...
        _ -> Left "Runtime error: ICall expects operator/function on stack"
```  
  
**Protection contre :**  
- Stack underflow  
- Appels avec arguments manquants  
- Opérations sur stack vide  
  
---  
  
## Limitations et vulnérabilités potentielles  
  
### 1. Pas de vérification d'overflow d'entiers  
  
**Problème :**  
- Les entiers Haskell sont des `Int` (64 bits signés)  
- Aucune vérification explicite d'overflow  
- Comportement dépendant de la plateforme (wrap-around en C, exception en Haskell sur dépassement)  
  
**Impact :**  
- Risque de valeurs incorrectes en cas de calculs très grands  
- Pas de détection d'overflow/underflow  
  
**Recommandation :**  
- Implémenter des vérifications explicites pour les opérations critiques  
- Ou utiliser des types big integer avec vérification  
  
### 2. Typage statique mais pas de vérification de types au compile-time  
  
**Problème :**  
- Le parser accepte tous les types déclarés  
- Pas de vérification de compatibilité de types avant l'exécution  
- Erreurs de type détectées uniquement au runtime  
  
**Exemple :**  
```uwu  
fun add int a, int b -> int  
~ push a + b  
nofun  
  
~ int result = add(true, false)  -- Erreur détectée seulement au runtime  
```  
  
**Recommandation :**  
- Implémenter un vérificateur de types au compile-time  
- Rejeter les programmes avec des erreurs de type avant l'exécution  
  
### 3. Pas de protection contre les boucles infinies  
  
**Problème :**  
- Aucune limite de temps d'exécution  
- Pas de détection de boucles infinies  
- Risque de DoS (Denial of Service) si programme malveillant  
  
**Exemple :**  
```uwu  
loop if true  
~ show "infinite"  
noloop  
```  
  
**Recommandation :**  
- Ajouter une limite d'instructions exécutées  
- Ou un timeout d'exécution  
- Ou détection heuristique de boucles infinies  
  
### 4. Pas de sandboxing  
  
**Problème :**  
- Accès au système de fichiers non contrôlé (via imports)  
- Pas de restriction sur les ressources système  
- Pas d'isolation entre programmes  
  
**Recommandation :**  
- Implémenter un système de permissions  
- Restreindre les imports à des chemins autorisés  
- Sandboxing pour l'exécution de bytecode non fiable  
  
### 5. Gestion d'erreurs basique  
  
**Problème :**  
- Toutes les erreurs arrêtent le programme (pas de gestion d'exceptions)  
- Pas de mécanisme de récupération d'erreur  
- Messages d'erreur peuvent exposer des détails internes  
  
**Recommandation :**  
- Implémenter un système d'exceptions structuré  
- Permettre la gestion d'erreurs par l'utilisateur  
- Améliorer les messages d'erreur pour la production  
  
### 6. Pas de vérification de récursion profonde  
  
**Problème :**  
- Récursion non limitée  
- Risque de stack overflow (de la VM Haskell, pas de la VM GLaDOS)  
- Pas de Tail Call Optimization (TCO)  
  
**Recommandation :**  
- Implémenter TCO pour éviter les stack overflows  
- Ou limiter la profondeur de récursion  
- Détection de récursion infinie  
  
### 7. Format bytecode non signé/vérifié  
  
**Problème :**  
- Pas de signature cryptographique des bytecodes  
- Pas de vérification d'intégrité  
- Risque d'exécution de bytecode modifié  
  
**Recommandation :**  
- Ajouter des checksums ou signatures  
- Vérification de l'intégrité au chargement  
  
---  
  
## Recommandations futures  
  
### Court terme  
  
1. **Vérificateur de types au compile-time**  
   - Analyser l'AST avant compilation  
   - Rejeter les programmes avec erreurs de type  
  
2. **Vérifications d'overflow explicites**  
   - Ajouter des checks pour les opérations arithmétiques critiques  
  
3. **Amélioration des messages d'erreur**  
   - Messages plus clairs et informatifs  
   - Contextualisation des erreurs  
  
### Moyen terme  
  
1. **Système d'exceptions**  
   - Exceptions structurées dans le langage  
   - Try-catch pour la gestion d'erreurs  
  
2. **Tail Call Optimization (TCO)**  
   - Optimisation des appels récursifs en queue  
   - Réduction du risque de stack overflow  
  
3. **Sandboxing**  
   - Isolation des programmes  
   - Restrictions sur les imports et accès système  
  
### Long terme  
  
1. **Vérification formelle**  
   - Preuves de sécurité  
   - Vérification de propriétés de sécurité  
  
2. **Système de permissions**  
   - Permissions granulaires  
   - Contrôle d'accès aux ressources  
  
3. **Signatures cryptographiques**  
   - Vérification d'intégrité des bytecodes  
   - Signature des modules  
  
---  
  
## Conclusion  
  
GLaDOS implémente plusieurs fonctionnalités de sécurité de base :  
  
**Forces :**  
- Vérification des divisions par zéro  
- Vérification des limites (bounds checking)  
- Typage statique  
- Gestion mémoire automatique (via Haskell)  
- Validation du linking  
- Gestion d'erreurs explicite  
  
**Comparaison avec d'autres langages :**  
- **Plus sûr que C/C++** : Pas de pointeurs nus, vérifications de limites  
- **Moins sûr que Rust** : Pas de système d'ownership, pas de vérifications au compile-time aussi strictes  
- **Similaire à Python** : Vérifications runtime, mais typage statique (avantage)  
  
**Orientation :** GLaDOS vise un équilibre entre sécurité et simplicité, avec des vérifications runtime essentielles et une base solide pour des améliorations futures.
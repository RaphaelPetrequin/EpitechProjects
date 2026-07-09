# Style de code et bonnes pratiques (Clean Code)

  

## Vue d'ensemble

  

GLaDOS suit des principes stricts de clean code et les meilleures pratiques Haskell. Le style de code est appliqué via des outils automatisés et nous maintenons des standards de qualité élevés dans tout le projet.

  

## Constructions interdites

  

Les constructions suivantes sont **strictement interdites** dans GLaDOS :

  

### 1. Fonctions unsafe

  

- `unsafePerformIO` — casse la transparence référentielle et la sécurité de types

- `unsafeCoerce` — contourne le système de types (sauf justifications très spécifiques)

- `unsafeInterleaveIO` — introduit un comportement imprévisible

- `unsafeDupablePerformIO` — conditions de course et comportement non déterministe

  

### 2. État mutable

  

- `IORef` — références mutables en `IO`

- `MVar` — variables mutables

- `STRef` — références mutables dans le monade `ST`

- `writeIORef` / `modifyIORef` — mutation directe

- Tout état global mutable

  

### 3. Fonctions partielles

  

- `head` / `tail` sur des listes potentiellement vides — utiliser le pattern matching ou des alternatives sûres

- opérateur `!!` — utiliser un accès indexé sûr

- `fromJust` — traiter explicitement le `Maybe`

- `error` en code de production — retourner `Either` ou utiliser une gestion d'erreurs appropriée

  

### 4. Effets de bord non contrôlés

  

- IO non contrôlé en dehors du monade `IO`

- Modifications d'état global

- Effets implicites dans des fonctions pures

  

## Pourquoi ces constructions sont interdites

  

| Construction | Raison |

|--------------|--------|

| **fonctions unsafe** | Brisent les garanties du système de types et rendent le raisonnement sur le code impossible |

| **état mutable** | Rendent le code plus difficile à tester, à raisonner et à paralléliser |

| **fonctions partielles** | Plantages à l'exécution sur cas limites ; violent le principe de fonctions totales |

| **IO non contrôlé** | Rend le code imprévisible et difficile à tester |

  

## Application du style

  

### Outils utilisés

  

1. **Fourmolu** — formateur de code pour un formatage cohérent

2. **Stylish-Haskell** — organisation des imports et des pragmas

  

### Lancer les vérifications de style

  

```bash

./scripts/style.sh

```

  

Ce script :

  

- Trouve tous les fichiers `.hs` (exclusion de `.stack-work/`)

- Lance **Fourmolu** pour formater le code

- Lance **Stylish-Haskell** pour organiser les imports et pragmas

- Applique les changements en place (`-i`)

  

### Mode verbeux

  

Pour un retour détaillé :

  

```bash

./scripts/style.sh --verbose

```

  

Affiche chaque fichier traité et les commandes exécutées.

  

## Fichiers de configuration

  

### `.style/fourmolu.yaml`

  

Configuration Fourmolu pour le formatage : indentation, longueur de ligne, espacement des opérateurs, formatage des commentaires.

  

### `.style/stylish-haskell.yaml`

  

Configuration Stylish-Haskell pour les imports : organisation des imports, ordre des pragmas, en-tête de module.

  

## Principes de Clean Code appliqués

  

### 1. Immutabilité

  

- Toutes les structures de données sont immuables par défaut

- Les fonctions opèrent sur des copies, pas par mutation

- Les changements d'état se font via passage d'environnement (monade `Env`)

  

**Exemple** :

  

```haskell

-- Bien :

evalProgram :: Env -> [Ast] -> [Either String (Env, Value)]

  

-- Mauvais :

modifyEnv :: IORef Env -> Ast -> IO ()

```

  

### 2. Sécurité de types

  

- Exploiter le système de types fort de Haskell

- Utiliser `Either`/`Maybe` pour la gestion d'erreurs (pas d'exceptions via fonctions partielles)

- Éviter les casts et coercions de types

  

**Exemple** :

  

```haskell

-- Bien : type d'erreur explicite

evalAST :: Env -> Ast -> Either String Value

  

-- Mauvais : fonction partielle pouvant crasher

evalAST env ast = fromJust (tryEval env ast)

```

  

### 3. Fonctions pures

  

- Séparer le calcul pur de l'IO

- Garder l'évaluateur (`evalAST`) pur

- Isoler l'IO dans `Runners.hs`

  

**Exemple** :

  

```haskell

-- Bien : `evalAST` est pure

evalAST :: Env -> Ast -> Either String Value

  

-- Mauvais : faire de l'IO dans une fonction pure

evalAST env ast = do

putStrLn "Evaluating..." -- Impossible dans du code pur

```

  

### 4. Pas d'état global

  

- Tout état est passé via paramètres de fonctions

- L'environnement est transmis explicitement aux fonctions d'évaluation

- Pas de dépendances cachées

  

### 5. Gestion des erreurs

  

- Utiliser `Either String Value` pour les erreurs runtime

- Utiliser `Maybe` pour les valeurs optionnelles

- Retourner des messages d'erreur significatifs

  

**Exemple** :

  

```haskell

-- Bien : gestion d'erreur explicite

case evalAST env expr of

Left err -> hPutStrLn stderr err

Right val -> print val

  

-- Mauvais : fonction partielle

let val = fromJust (tryEval env expr)

```

  

## Organisation des modules

  

Chaque module a une responsabilité claire :

  

- `Parser.hs` — parsing uniquement (pur)

- `AST.hs` — définitions AST et conversions (pur)

- `SExpr.hs` — structures S-expression (pur)

- `Eval.hs` — logique d'évaluation (pur)

- `Value.hs` — valeurs runtime (pur)

- `Env.hs` — fonctions builtin et environnements (pur)

- `Builtins/` — implémentations des fonctions builtin (pur)

- `Runners.hs` — orchestration IO et interaction utilisateur

- `CLI.hs` — interface en ligne de commande

  

## Conséquences en cas de violation

  

Tout usage d'une construction interdite sans **justification écrite explicite** entraînera :

  

1. Rejet en revue de code

2. Blocage du merge vers la branche `main`

3. Refactorisation requise avant acceptation

4. Provoquer la mort du développeur

  

## Références

  

- [Haskell Style Guide](https://wiki.haskell.org/HaskellStyleGuide)

- [Fourmolu](https://github.com/fourmolu/fourmolu)

- [Stylish-Haskell](https://github.com/haskell/stylish-haskell)

- [Functional Programming Principles](https://en.wikipedia.org/wiki/Functional_programming)

  

## Contribution

  

Avant de soumettre une pull request :

  

1. Lancez `./scripts/style.sh` pour formater le code

2. Vérifiez qu'aucune fonction unsafe n'est utilisée

3. Assurez-vous qu'aucun état mutable n'a été introduit

4. Écrivez des tests pour les nouvelles fonctionnalités
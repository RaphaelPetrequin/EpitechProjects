# Compilateur

  

## Vue d'Ensemble

  

Le boulot du compilateur est simple : prendre un AST (ce que le parser produit) et le transformer en bytecode (ce que la VM exécute). Ça a l'air simple, mais le diable est dans les détails.

  

## Deux Modes, Un Objectif

  

On a deux cibles de compilation :

  

### Mode VM (par défaut)

Produit du bytecode stack-based pour la VM GLaDOS. C'est ce que t'obtiens avec `glados build`.

  

### Mode Natif

Produit de l'assembleur x86_64 qui est assemblé en binaire ELF. Utilise `glados native` pour ça.

  

Les deux modes partagent le même front-end (parsing, AST) mais divergent à la génération de code.

  

## Comment les Expressions se Compilent

  

Regardons quelques exemples pour voir comment le code source devient des instructions.

  

### Valeurs Simples

  

```uwu

~ 42

```

  

Devient :

```

IPush (VInt 42)

```

  

Facile. On push juste la valeur.

  

### Opérations Binaires

  

```uwu

~ 1 + 2

```

  

Devient :

```

IPush (VInt 2) -- Push l'opérande droite d'abord

IPush (VInt 1) -- Puis la gauche

IPush (VOp OAdd) -- Puis l'opérateur

ICall -- Applique

```

  

Pourquoi de droite à gauche ? Parce que quand `ICall` pop la stack, il récupère `op`, puis `gauche`, puis `droite` - qui est l'ordre dont on a besoin pour `gauche op droite`.

  

### Variables

  

```uwu

~ int x = 10

~ x + 5

```

  

Devient :

```

IPush (VInt 10)

ISetVar "x"

IGetVar "x"

IPush (VInt 5)

IPush (VOp OAdd)

ICall

```

  

### Appels de Fonction

  

```uwu

~ foo(1, 2)

```

  

Devient :

```

IPush (VInt 2) -- Args de droite à gauche

IPush (VInt 1)

ICallFunc "foo" 2 -- Appel avec nombre d'args

```

  

## Comment les Statements se Compilent

  

### Conditionnelles

  

```uwu

~ if x > 0

~ show 1

~ noif

```

  

Devient :

```

IGetVar "x"

IPush (VInt 0)

IPush (VOp OGreater)

ICall

IJumpIfFalse +3 -- Saute le corps si faux

IPush (VInt 1)

IShow

-- (continue ici)

```

  

La partie délicate c'est calculer les offsets de saut. On fait une première passe pour compter les instructions, puis on remplit les offsets.

  

### Boucles

  

```uwu

~ loop if x > 0

~ x -= 1

~ noloop

```

  

Devient :

```

label_start:

IGetVar "x"

IPush (VInt 0)

IPush (VOp OGreater)

ICall

IJumpIfFalse label_end

IGetVar "x"

IPush (VInt 1)

IPush (VOp OSub)

ICall

ISetVar "x"

IJump label_start

label_end:

```

  

## Opérations Mémoire

  

Ajoutées récemment, elles suivent le même pattern.

  

### Allocation

  

```uwu

~ pointew buf = mawwoc(10)

```

  

Devient :

```

IPush (VInt 10) -- Taille

IMalloc -- Retourne pointeur

ISetVar "buf"

```

  

### Lecture/Écriture

  

```uwu

~ memwwite(buf, 0, 42)

~ int val = memwead(buf, 0)

```

  

Devient :

```

IGetVar "buf"

IPush (VInt 0)

IPush (VInt 42)

IMemWrite

  

IGetVar "buf"

IPush (VInt 0)

IMemRead

ISetVar "val"

```

  

### Libération

  

```uwu

~ fwee(buf)

```

  

Devient :

```

IGetVar "buf"

IFree

```

  

## Structure du Compilateur

  

```

src/Compiler/

├── Compiler.hs -- Point d'entrée principal, orchestration

├── Expr.hs -- Compilation des expressions

├── Stmt.hs -- Compilation des statements

└── Types.hs -- Utilitaires de type, conversion d'opérateurs

```

  

### Pourquoi le Découper ?

  

À l'origine tout était dans un fichier. Il a grandi à 800+ lignes et c'était devenu ingérable. Séparer par responsabilité a rendu le code gérable :

  

- **Expr.hs** - "Comment je compile cette expression ?"

- **Stmt.hs** - "Comment je compile ce statement ?"

- **Compiler.hs** - "Comment je compile un programme entier ?"

  

Chaque module a une responsabilité claire.

  

## Gestion des Erreurs

  

Le compilateur peut échouer pour plusieurs raisons :

- Variables non définies

- Type mismatches

- Opérations invalides

  

On utilise `Either CompileError [Instruction]` partout :

```haskell

compile :: Expr -> Either CompileError [Instruction]

```

  

Les erreurs remontent avec du contexte, donc t'as des messages comme :

```

Compile error: undefined variable 'foo' in expression at line 42

```

  

## Optimisation (Ou Son Absence)

  

On fait pas beaucoup d'optimisation. Voilà pourquoi :

  

1. **Simplicité** - Chaque optimisation est une source potentielle de bugs

2. **Transparence** - Ce que t'écris c'est ce qui tourne

3. **Debuggabilité** - Le code optimisé est plus dur à tracer

  

La seule optimisation qu'on fait : le constant folding pour les cas évidents comme `1 + 2` → `3`.

  

Si t'as besoin de vitesse, le backend natif est la réponse, pas des passes d'optimisation.

  

## Ajouter de Nouvelles Features

  

Quand on a ajouté les opérations mémoire, voilà ce qu'on a touché :

  

1. **AST.hs** - Nouveaux types d'expression/statement

2. **Parser.hs** - Nouvelle syntaxe

3. **Compiler/Expr.hs** - Nouveaux cas d'expression

4. **Compiler/Stmt.hs** - Nouveaux cas de statement

5. **VM/Type.hs** - Nouvelles instructions

6. **VM/Exec.hs** - Nouveaux handlers d'instruction

  

Le pattern est toujours le même : AST → Parser → Compiler → VM. Suis le flux de données.
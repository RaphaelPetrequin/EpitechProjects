# Machine Virtuelle (VM)

  

## Vue d'ensemble

  

La VM GLaDOS est une machine virtuelle stack-based qui exécute du bytecode compilé. Si t'as déjà utilisé la JVM ou l'interpréteur bytecode de Python, le concept est similaire - mais plus simple.

  

**Distinction importante** : La VM est stack-based pour l'*exécution*, mais a aussi un *heap* pour l'allocation mémoire dynamique. Ce sont deux concepts séparés :

- **Stack** = Comment les instructions passent les données (modèle push/pop)

- **Heap** = Où vit la mémoire allouée dynamiquement (`mawwoc`/`fwee`)

  

C'est comme en C : les appels de fonction utilisent la stack, mais `malloc` te donne de la mémoire heap. Même idée ici.

  

## Pourquoi Stack-Based ?

  

On avait deux options : stack-based ou register-based.

  

**Stack-based** (notre choix) :

- Push les valeurs sur une pile

- Les opérations pop les opérandes et push les résultats

- Pas besoin de tracker quel registre contient quoi

  

**Register-based** (comme Lua 5.0+) :

- Les valeurs vivent dans des registres virtuels

- Les instructions spécifient les registres source/destination

- Exécution plus rapide, compilation plus complexe

  

On est partis sur stack-based parce que :

1. Le compilateur est beaucoup plus simple - tu push, tu opères, tu push, tu opères

2. Le bytecode est plus compact - pas d'opérandes registre dans chaque instruction

3. Le debug est plus facile - suffit de print la stack

  

La perte de perf est réelle mais acceptable. Pour un langage axé sur l'apprentissage et le fun, la simplicité gagne.

  

## Jeu d'Instructions

  

### Opérations Stack

  

| Instruction | Description |
|-------------|-------------|
| `IPush val` | Push une valeur sur la stack |
| `IPop` | Retire la valeur du sommet |
| `IDup` | Duplique la valeur du sommet |
| `ISwap` | Échange les deux valeurs du sommet |

  

### Arithmétique & Logique

  

| Instruction | Description |
|-------------|-------------|
| `ICall` | Appelle un opérateur (pop op + 2 args, push résultat) |
| `IOp op` | Applique un opérateur binaire |

  

L'instruction `ICall` est intéressante - elle attend sur la stack : `[arg2, arg1, opérateur]` et applique l'opérateur. Ça nous permet de traiter les opérateurs comme des valeurs de première classe.

  

### Variables

  

| Instruction | Description |

|-------------|-------------|

| `IGetVar nom` | Push la valeur de la variable sur la stack |

| `ISetVar nom` | Pop la stack et stocke dans la variable |

  

### Contrôle de Flux

  

| Instruction | Description |

|-------------|-------------|

| `IJump offset` | Saut inconditionnel |

| `IJumpIfFalse offset` | Saut si le sommet de stack est faux |

| `IReturn` | Retour de fonction |

| `IRet` | Retour avec valeur sur stack |

  

### Fonctions

  

| Instruction | Description |
|-------------|-------------|
| `ICallFunc nom nargs` | Appelle une fonction avec n arguments |
| `IDefineFunc nom` | Début de définition de fonction |
| `IEndFunc` | Fin de définition de fonction |

  

### I/O

  

| Instruction | Description |
|-------------|-------------|
| `IPrint` | Affiche le sommet de stack |
| `IShow` | Affiche sans newline |

  

### Opérations Mémoire

  

| Instruction | Description |
|-------------|-------------|
| `IMalloc` | Alloue de la mémoire (taille sur stack) |
| `IFree` | Libère de la mémoire (pointeur sur stack) |
| `IMemRead` | Lit depuis la mémoire (ptr, offset sur stack) |
| `IMemWrite` | Écrit en mémoire (ptr, offset, valeur sur stack) |
| `IMemSize` | Récupère la taille du bloc (pointeur sur stack) |

  

## Modèle d'Exécution

  

### L'État

  

```haskell

data ExecState = ExecState

{ esEnv :: Environment -- Variables

, esHeap :: Heap -- Blocs mémoire

, esOutputs :: [String] -- Sortie affichée

}

```

  

La VM maintient :

- Un **environnement** qui mappe les noms aux valeurs

- Un **heap** pour la mémoire dynamique

- Un **buffer de sortie** pour les print

  

### Comment l'Exécution Fonctionne

  

```

1. Récupère l'instruction à la position courante

2. Exécute l'instruction (peut modifier stack, env, heap)

3. Avance la position (ou saute)

4. Répète jusqu'à la fin

```

  

Pour un exemple simple, traçons `1 + 2` :

  

```

Instructions: [IPush 2, IPush 1, IPush (VOp OAdd), ICall]

  

Étape 1: IPush 2

Stack: [2]

  

Étape 2: IPush 1

Stack: [2, 1]

  

Étape 3: IPush (VOp OAdd)

Stack: [2, 1, +]

  

Étape 4: ICall

Pop opérateur (+), pop args (1, 2)

Calcule 1 + 2 = 3

Stack: [3]

```

  

### Gestion des Erreurs

  

La VM peut échouer de plusieurs façons :

- Stack underflow (pop sur stack vide)

- Variable non définie

- Type mismatch

- Erreurs mémoire (null ptr, bounds, etc.)

  

Toutes les erreurs incluent du contexte sur ce qui a foiré. Pas d'échecs silencieux.

  

## La Mémoire dans la VM

  

Le heap de la VM est une map des adresses vers les blocs mémoire :

  

```haskell

data Heap = Heap

{ heapBlocks :: Map Address MemoryBlock

, heapFreed :: Set Address -- Pour la détection use-after-free

, heapNextAddr :: Address

}

```

  

Quand t'appelles `mawwoc(10)` :

1. La VM pop la taille (10)

2. Alloue un nouveau bloc avec 10 slots

3. Push l'adresse du pointeur

  

Quand t'appelles `fwee(ptr)` :

1. La VM pop le pointeur

2. Déplace le bloc de actif à freed

3. Les futurs accès échoueront

  

Ce design attrape les bugs mémoire courants qui corrompraient silencieusement la mémoire en C.

  

## Considérations de Performance

  

La VM n'essaie pas d'être rapide - elle essaie d'être correcte et debuggable. Cela dit, on a fait quelques choix :

  

- **Évaluation paresseuse** quand possible

- **Lookup de fonction direct** (Map, pas de recherche linéaire)

- **Optimisation des appels de queue** pour les fonctions récursives

  

Si t'as besoin de vitesse, utilise `glados native` pour compiler en x86_64.

  

## Conseils de Debug

  

Quand quelque chose va mal :

  

1. Utilise `glados disasm fichier.gbc` pour voir le bytecode

2. Vérifie que la séquence d'instructions a du sens

3. Cherche les déséquilibres de stack (plus de pops que de pushs)

  

Le bug le plus courant c'est d'oublier que `ICall` pop 3 valeurs mais n'en push qu'une.
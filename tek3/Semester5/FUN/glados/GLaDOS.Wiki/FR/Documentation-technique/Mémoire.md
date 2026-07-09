# Gestion Mémoire

  

## Pourquoi la Mémoire Manuelle ?

  

La plupart des langages modernes ont un garbage collector. Alors pourquoi on est partis sur de la mémoire manuelle ?

  

1. **Valeur éducative** - Comprendre la mémoire aide à comprendre les ordis

2. **Prévisibilité** - Pas de pauses GC, pas d'allocations cachées

3. **Contrôle** - Tu décides quand la mémoire est libérée

4. **Simplicité** - Implémenter un GC c'est complexe ; malloc/free c'est direct

  

Cela dit, la mémoire manuelle c'est error-prone. Donc on a ajouté des vérifications de sécurité qui attrapent les bugs courants au runtime au lieu de corrompre silencieusement la mémoire.

  

## La Syntaxe UwU

  

On a gardé le thème mignon :

  

| Opération | Équivalent C | Syntaxe UwU |
|-----------|--------------|-------------|
| Allouer | `malloc(n)` | `mawwoc(n)` |
| Libérer | `free(ptr)` | `fwee(ptr)` |
| Lire | `ptr[i]` | `memwead(ptr, i)` |
| Écrire | `ptr[i] = v` | `memwwite(ptr, i, v)` |
| Taille | (pas d'équiv) | `memsizew(ptr)` |

  

Le type pour les pointeurs c'est `pointew`.

  

## Comment Ça Marche

  

### Allocation

  

```uwu

pointew buf = mawwoc(10)

```

  

Ça alloue un bloc de 10 cellules. Chaque cellule peut contenir une valeur (int, pointeur, etc.). Le pointeur retourné est juste une adresse entière en interne.

  

### Écriture

  

```uwu

memwwite(buf, 0, 42) ~~ buf[0] = 42

memwwite(buf, 5, 100) ~~ buf[5] = 100

```

  

L'offset est zero-based. Écrire en dehors des limites du bloc est une erreur.

  

### Lecture

  

```uwu

int x = memwead(buf, 0) ~~ x = buf[0]

```

  

Retourne la valeur à cet offset. Lire des cellules non initialisées retourne 0 (on zero-initialise).

  

### Récupérer la Taille

  

```uwu

int size = memsizew(buf) ~~ size = 10

```

  

Utile quand tu passes un pointeur à une fonction et que tu dois savoir quelle taille il fait.

  

### Libération

  

```uwu

fwee(buf)

```

  

Marque la mémoire comme libérée. Le pointeur devient invalide.

  

## Fonctionnalités de Sécurité

  

### Détection de Pointeur Null

  

```uwu

pointew p = 0 ~~ pointeur null

memwead(p, 0) ~~ Runtime error: null pointer access

```

  

L'adresse 0 est réservée comme null. Toute opération dessus échoue.

  

### Vérification des Limites

  

```uwu

pointew buf = mawwoc(5)

memwwite(buf, 10, 42) ~~ Runtime error: out of bounds access at 1[10]

```

  

Chaque lecture/écriture vérifie que l'offset est dans `[0, taille)`.

  

### Détection Double Free

  

```uwu

pointew buf = mawwoc(10)

fwee(buf)

fwee(buf) ~~ Runtime error: double free: 1

```

  

On track quelles adresses ont été libérées. Libérer deux fois c'est une erreur.

  

### Détection Use After Free

  

```uwu

pointew buf = mawwoc(10)

fwee(buf)

memwead(buf, 0) ~~ Runtime error: use after free: 1

```

  

Après libération, l'adresse est marquée comme "freed mais pas réallouée". Tout accès dessus échoue.

  

### Détection Taille Invalide

  

```uwu

pointew buf = mawwoc(0) ~~ Runtime error: allocation failed for size 0

pointew buf = mawwoc(-5) ~~ Runtime error: allocation failed for size -5

```

  

Tu peux pas allouer zéro ou négatif octets.

  

## Détails d'Implémentation

  

### La Structure du Heap

  

```haskell

data Heap = Heap

{ heapBlocks :: Map Address MemoryBlock

, heapFreed :: Set Address

, heapNextAddr :: Address

}

  

data MemoryBlock = MemoryBlock

{ blockSize :: Size

, blockData :: Map Offset Value

}

```

  

Le heap est une map d'adresses vers blocs. Chaque bloc connaît sa taille et stocke les valeurs par offset.

  

### Pourquoi Tracker les Adresses Libérées ?

  

```haskell

heapFreed :: Set Address

```

  

C'est la clé pour la détection use-after-free. Quand tu libères un bloc, on :

1. Le retire de `heapBlocks`

2. Ajoute son adresse à `heapFreed`

  

Sur toute opération mémoire, on vérifie :

1. L'adresse est dans `heapBlocks` ? → Valide

2. L'adresse est dans `heapFreed` ? → Use after free !

3. Ni l'un ni l'autre ? → Pointeur invalide

  

Ça utilise plus de mémoire mais attrape des bugs qui seraient silencieux en C.

  

### Le Type Pointeur

  

```haskell

newtype Pointer = Pointer { ptrAddress :: Address }

type Address = Int

```

  

Un pointeur c'est juste un entier wrappé. L'adresse 0 est null. Les adresses sont assignées séquentiellement à partir de 1.

  

### Erreurs Mémoire

  

```haskell

data MemoryError

= NullPointerAccess

| InvalidPointer Address

| DoubleFree Address

| OutOfBounds Address Offset

| UseAfterFree Address

```

  

Chaque erreur porte du contexte pour que tu saches ce qui a foiré.

  

## Intégration VM

  

L'état d'exécution de la VM inclut le heap :

  

```haskell

data ExecState = ExecState

{ esEnv :: Environment

, esHeap :: Heap -- ← La mémoire vit ici

, esOutputs :: [String]

}

```

  

Les instructions mémoire modifient `esHeap` :

  

```haskell

execInstr IMalloc state stack = do

let (VInt size : rest) = stack

(ptr, newHeap) <- malloc size (esHeap state)

return (state { esHeap = newHeap }, VPointer ptr : rest)

```

  

## Exemple : Tableau Dynamique

  

Voici un exemple plus complet :

  

```uwu

fun make_array int size -> pointew

~ pointew arr = mawwoc(size)

~ int i = 0

~ loop if i < size

~ memwwite(arr, i, i * i)

~ i += 1

~ noloop

~ arr

nofun

  

fun sum_array pointew arr, int size -> int

~ int total = 0

~ int i = 0

~ loop if i < size

~ total += memwead(arr, i)

~ i += 1

~ noloop

~ total

nofun

  

fun main nothing -> int

~ pointew squares = make_array(5)

~ int result = sum_array(squares, 5)

~ show result

~ fwee(squares)

~ 0

nofun

```

  

Ça crée un tableau de carrés [0, 1, 4, 9, 16], les somme (30), et nettoie.

  

## Améliorations Futures

  

Des trucs qu'on pourrait ajouter :

  

- **Garbage collection** - Gestion mémoire automatique en option

- **Reference counting** - Plus simple qu'un GC complet

- **Memory pools** - Allocation plus rapide pour objets de même taille

- **Mode debug** - Tracker les sites d'allocation pour la détection de fuites

  

Pour l'instant, la mémoire manuelle avec vérifications de sécurité c'est un bon équilibre entre contrôle et sécurité.
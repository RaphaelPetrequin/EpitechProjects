# Format Binaire (.gbc / .owo)

  

## Extensions de Fichiers

  

GLaDOS utilise deux formats binaires :

  

- **`.owo`** - Fichier objet (un seul module compilé)

- **`.gbc`** - GLaDOS Bytecode (exécutable linké)

  

La différence ? Un `.owo` c'est comme un `.o` en C - c'est un fichier source compilé. Un `.gbc` c'est comme un exécutable - c'est plusieurs `.owo` linkés ensemble avec un point d'entrée.

  

## Pourquoi un Format Custom ?

  

On a considéré des formats existants :

- **LLVM Bitcode** - Trop lourd, ajoute une dépendance LLVM

- **WebAssembly** - Modèle d'exécution différent

- **JVM Class files** - Hypothèses spécifiques à Java

  

Nos besoins étaient simples :

1. Stocker les fonctions et leur bytecode

2. Stocker les valeurs constantes

3. Supporter le linking de plusieurs fichiers

4. Être facile à debug (lisible avec un éditeur hexa)

  

Donc on a fait le nôtre. C'est pas fancy, mais ça marche.

  

## Le Format GBC1

  

```

┌─────────────────────────────────────┐

│ En-tête │

├─────────────────────────────────────┤

│ Magic Number "GBC1" 4 octets │

│ Version uint32 4 octets │

│ Flags uint32 4 octets │

│ Point d'entrée string variable │

├─────────────────────────────────────┤

│ Table des Fonctions │

├─────────────────────────────────────┤

│ Nb Fonctions uint32 4 octets │

│ Fonctions... variable │

├─────────────────────────────────────┤

│ Flux d'Instructions │

├─────────────────────────────────────┤

│ Instructions... variable │

└─────────────────────────────────────┘

```

  

### Magic Number

  

Chaque fichier `.gbc` commence par `GBC1` (0x47 0x42 0x43 0x31). Ça nous permet de valider rapidement qu'un fichier est vraiment un binaire GLaDOS et pas du n'importe quoi.

  

### Chaînes

  

Les chaînes sont préfixées par leur longueur :

```

[longueur: 4 octets][contenu: longueur octets]

```

  

Exemple : "main" → `04 00 00 00 6D 61 69 6E`

  

### Valeurs

  

Les valeurs sont taguées avec un octet de type :

  

| Tag | Type | Format |
|-----|------|--------|
| 0x00 | Int | 4 octets signé |
| 0x01 | Float | 8 octets IEEE754 |
| 0x02 | Bool | 1 octet (0/1) |
| 0x03 | String | préfixé par longueur |
| 0x04 | List | count + éléments |
| 0x05 | Operator | 1 octet code op |
| 0x06 | Pointer | 4 octets adresse |

  

### Instructions

  

Chaque instruction est un octet opcode suivi de ses arguments :

  

```

┌──────────┬─────────────────────┐

│ Opcode │ Arguments │

│ 1 octet │ variable │

└──────────┴─────────────────────┘

```

  

#### Table des Opcodes

  

| Opcode | Instruction | Arguments |
|--------|-------------|-----------|
| 0x01 | IPush | valeur |
| 0x02 | IPop | - |
| 0x03 | ICall | - |
| 0x04 | IJump | offset (4 octets) |
| 0x05 | IJumpIfFalse | offset (4 octets) |
| 0x06 | IGetVar | nom (string) |
| 0x07 | ISetVar | nom (string) |
| 0x08 | ICallFunc | nom, argcount |
| 0x09 | IRet | - |
| 0x0A | IPrint | - |
| 0x0B | IShow | - |
| 0x0C | IOp | opérateur |
| 0x0D | IDefineFunc | nom, params |
| 0x0E | IEndFunc | - |
| 0x0F | IMalloc | - |
| 0x10 | IFree | - |
| 0x11 | IMemRead | - |
| 0x12 | IMemWrite | - |
| 0x13 | IMemSize | - |

  

## Code de Sérialisation

  

La sérialisation vit dans `src/Binary/` :

  

```

Binary/

├── Types.hs -- Constantes opcode, valeurs de tag

├── Serialize.hs -- Encodage (Haskell → octets)

└── Deserialize.hs -- Décodage (octets → Haskell)

```

  

### Exemple d'Encodage

  

```haskell

serializeInstr :: Instruction -> ByteString

serializeInstr (IPush val) =

BS.singleton opPush <> serializeValue val

serializeInstr IMalloc =

BS.singleton opMalloc

```

  

### Exemple de Décodage

  

```haskell

deserializeInstr :: ByteString -> Maybe (Instruction, ByteString)

deserializeInstr bs = case BS.uncons bs of

Just (op, rest)

| op == opPush -> deserializePush rest

| op == opMalloc -> Just (IMalloc, rest)

_ -> Nothing

```

  

## Désassemblage

  

Tu peux inspecter n'importe quel fichier `.gbc` ou `.owo` :

  

```bash

glados disasm monprogramme.gbc

```

  

La sortie ressemble à :

```

Function: main (0 params)

0000: IPush (VInt 10)

0001: IMalloc

0002: ISetVar "buf"

0003: IGetVar "buf"

0004: IFree

0005: IPush (VInt 0)

0006: IRet

```

  

C'est inestimable pour debug les problèmes de compilateur.

  

## Versioning

  

Le champ version nous permet de faire évoluer le format sans casser les anciens fichiers. La version actuelle est 1. Si on ajoute de nouvelles instructions, on bump la version et le loader peut gérer les deux.

  

## Endianness

  

Tout est little-endian (natif x86). On supporte pas les machines big-endian. Si quelqu'un veut faire tourner GLaDOS sur un mainframe, il peut soumettre une PR.
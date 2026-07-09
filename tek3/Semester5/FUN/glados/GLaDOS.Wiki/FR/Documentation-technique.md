# Documentation technique

Cette section présente une vue d’ensemble de l’architecture interne et de
l’implémentation du langage **GLaDOS** et de son environnement d’exécution.
Chaque page documente un sous-système central, de l’analyse et la compilation
jusqu’à l’exécution et aux formats binaires.

## Modules

- **[Style De Code](/FR/Documentation-technique/Style-de-code)**
  Comment le code dans GlaDOS doit être architecturé

- **[Binaire](/FR/Documentation-technique/Binaire)**  
  Formats binaires de GLaDOS (`.owo` et `.gbc`), incluant la structure des fichiers,
  l’encodage des instructions, la sérialisation, le versioning et le désassemblage.

- **[Compilation](/FR/Documentation-technique/Compilation)**  
  Chaîne de compilation complète : analyse du code source, génération de l’AST,
  compilation en bytecode, édition de liens, exécution sur la VM et génération de
  code natif.

- **[Compilateur](/FR/Documentation-technique/Compilateur)**  
  Fonctionnement interne du compilateur : transformation des expressions et
  instructions, génération du bytecode, gestion des erreurs et choix de conception.

- **[VM](/FR/Documentation-Technique/VM)**  
  Modèle d’exécution à pile, jeu d’instructions, comportement à l’exécution,
  gestion des erreurs et considérations de performance.

- **[Mémoire](/FR/Documentation-technique/Mémoire)**  
  Modèle de gestion mémoire manuelle (`mawwoc` / `fwee`), structure du tas (heap),
  mécanismes de sécurité à l’exécution et intégration avec la VM.

- **[Sécurité](/FR/Documentation-technique/Sécurité)**  
  Modèle de sécurité de GLaDOS : vérifications de sécurité à l’exécution,
  isolation des erreurs, comparaisons avec d’autres langages, limitations
  connues et pistes de renforcement futures.
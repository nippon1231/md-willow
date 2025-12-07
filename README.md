# Jeu de Plateforme SGDK

## Description
Jeu de plateforme développé avec SGDK (Sega Genesis Development Kit) pour Mega Drive/Genesis.

## Fonctionnalités Implémentées

### Contrôles du Joueur
- **Gauche/Droite** : Déplacement horizontal
- **Touche A** : Saut
- **Touche B** : Tir de boule de feu
- **Bas + A** : Descendre à travers les plateformes traversables

### Mécaniques de Gameplay

#### 1. Déplacement et Physique
- Déplacement fluide gauche/droite
- Gravité réaliste
- Vitesse de chute maximale pour éviter les bugs

#### 2. Saut
- Saut simple avec la touche A
- Force de saut ajustable

#### 3. Wall Slide (Glissement sur Murs)
- Le joueur glisse lentement le long des murs verticaux
- Détection automatique des murs à gauche et à droite
- Vitesse de glissement réduite
- Possibilité de faire un wall jump depuis un mur

#### 4. Wall Jump
- Sauter depuis un mur en appuyant sur A pendant un wallslide
- Projection dans la direction opposée au mur
- Force horizontale et verticale pour un saut dynamique

#### 5. Plateformes Traversables
- Plateformes qu'on peut traverser de bas en haut
- On peut atterrir dessus par le dessus
- Descente en maintenant **Bas + A**
- Pas de collision avec le plafond

#### 6. Plateformes Mouvantes
- Plateformes qui se déplacent horizontalement
- Mouvement entre deux points définis
- Également traversables comme les plateformes fixes

#### 7. Système de Tir
- Boules de feu tirées avec la touche B
- Direction selon l'orientation du joueur
- Cooldown entre les tirs pour éviter le spam
- Maximum de 10 projectiles simultanés

## Structure du Code

### Fichiers Principaux

#### `src/main.c`
- Boucle principale du jeu
- Initialisation du VDP et des systèmes
- Synchronisation verticale

#### `src/player.c`
- Gestion complète du joueur
- Input handling (contrôles)
- Physique (gravité, vélocité)
- Détection de collisions
- Animations

#### `src/levels.c`
- Système de plateformes
- Définition des niveaux
- Détection de collision sol/plafond/murs
- Gestion des plateformes mouvantes
- Identification des plateformes traversables

#### `src/bullets.c`
- Système de projectiles du joueur
- Gestion du pool de bullets
- Mise à jour des positions
- Système de projectiles ennemis (préparé pour l'avenir)

### Fichiers Headers

#### `res/player.h`
- Structure Player avec tous les états
- Définitions des animations
- Déclarations des fonctions

#### `res/levels.h`
- Structure Platform
- Types de plateformes (SOLID, PASSTHROUGH, MOVING)
- Déclarations des fonctions de collision

#### `res/bullets.h`
- Structures des projectiles
- Constantes de vitesse

#### `res/game.h`
- GameState global
- Tableaux de bullets
- Constantes d'animations

## Constantes Ajustables

Dans `src/player.c`, vous pouvez modifier :
```c
#define PLAYER_SPEED FIX32(3.0)          // Vitesse de déplacement
#define PLAYER_JUMP_FORCE FIX32(-7.5)    // Force du saut
#define GRAVITY FIX32(0.4)                // Gravité
#define MAX_FALL_SPEED FIX32(8.0)         // Vitesse de chute max
#define WALLSLIDE_SPEED FIX32(1.5)        // Vitesse du wallslide
#define WALLJUMP_X_FORCE FIX32(5.0)       // Force horizontale du wall jump
#define WALLJUMP_Y_FORCE FIX32(-7.0)      // Force verticale du wall jump
#define FIRE_COOLDOWN 15                  // Délai entre les tirs (frames)
```

## Configuration des Plateformes

Dans `src/levels.c`, fonction `level_init()`, vous pouvez :
- Ajouter/modifier des plateformes
- Changer les positions et dimensions
- Définir les trajectoires des plateformes mouvantes
- Créer des murs pour le wallslide

Exemple :
```c
platforms[0].x = 0;              // Position X
platforms[0].y = 200;            // Position Y
platforms[0].width = 320;        // Largeur
platforms[0].height = 24;        // Hauteur
platforms[0].type = PLATFORM_SOLID;  // Type de plateforme
platforms[0].active = TRUE;      // Activée
```

Pour une plateforme mouvante :
```c
platforms[2].type = PLATFORM_MOVING;
platforms[2].startX = 120;       // Position de départ
platforms[2].endX = 200;         // Position d'arrivée
platforms[2].moveSpeed = 1;      // Vitesse de déplacement
platforms[2].direction = 1;      // Direction initiale
```

## Ressources Nécessaires

Pour que le jeu fonctionne, vous devez créer les sprites suivants dans `res/resources.res` :

1. **spr_player** : Sprite du joueur avec animations
   - ANIM_IDLE (0) : Repos
   - ANIM_WALK (1) : Marche
   - ANIM_CROUCH (2) : Accroupi
   - ANIM_FIRE (3) : Tir
   - ANIM_JUMP (4) : Saut
   - ANIM_SLIDE (7) : Wallslide

2. **spr_fireball** : Sprite de la boule de feu

3. **spr_enemy_bullet** : Sprite des projectiles ennemis

## Compilation

Pour compiler le projet avec SGDK :

```bash
make -f %GDK%/makefile.gen
```

Ou utilisez l'environnement de développement SGDK de votre choix.

## Améliorations Futures

- Ennemis avec IA
- Collectibles (pièces, power-ups)
- Système de vie et de dégâts
- Plusieurs niveaux
- Boss de fin de niveau
- Système de score
- Effets sonores et musique
- Animations de particules
- Menu principal

## Notes Techniques

- Le système utilise les fix32 de SGDK pour les calculs de physique précis
- Les collisions sont basées sur des rectangles (AABB)
- Le système de plateformes supporte jusqu'à 10 plateformes (MAX_PLATFORMS)
- Le système de bullets supporte jusqu'à 10 projectiles simultanés (MAX_BULLETS)

## Licence

Projet libre - Utilisez et modifiez comme vous le souhaitez !

# Guide des Mécaniques de Gameplay

## Contrôles

| Touche | Action |
|--------|--------|
| ← → | Déplacement gauche/droite |
| A | Saut / Wall Jump |
| B | Tir de boule de feu |
| ↓ + A | Descendre à travers plateforme traversable |

## Mécaniques Détaillées

### 1. Déplacement Horizontal
- Vitesse constante de 3.0 pixels/frame
- Changement instantané de direction
- Le sprite se retourne selon la direction

### 2. Saut Standard
- Force de saut : -7.5 (vers le haut)
- Un seul saut depuis le sol
- Pas de contrôle de hauteur (saut fixe)

### 3. Wall Slide (Glissement sur Mur)

**Conditions d'activation :**
- Le joueur doit être dans les airs (pas au sol)
- Le joueur doit être en contact avec un mur vertical
- Le joueur doit être en train de descendre (vy > 0)

**Comportement :**
- La vitesse de chute est réduite à 1.5 au lieu de la chute normale
- Le joueur "colle" au mur
- L'animation ANIM_SLIDE est affichée
- Le joueur peut faire un wall jump depuis cette position

**Détection des murs :**
- Collision vérifiée à -8 pixels pour le mur gauche
- Collision vérifiée à +8 pixels pour le mur droit
- Seules les plateformes de type SOLID peuvent servir de murs

### 4. Wall Jump

**Conditions :**
- Doit être en état de wall slide (onWall = TRUE)
- Appuyer sur la touche A

**Effets :**
- Force verticale : -7.0 (saut vers le haut)
- Force horizontale : 5.0 dans la direction opposée au mur
- Sort automatiquement de l'état wall slide
- Permet d'atteindre des plateformes plus hautes

### 5. Plateformes Traversables

**Caractéristiques :**
- Type : PLATFORM_PASSTHROUGH ou PLATFORM_MOVING
- On peut passer à travers de bas en haut
- On peut atterrir dessus de haut en bas
- Pas de collision avec le "plafond" de ces plateformes

**Descente :**
1. Le joueur doit être sur une plateforme traversable (onGround = TRUE)
2. Maintenir ↓ (bas) enfoncé
3. Appuyer sur A (saut)
4. Le joueur descend de 8 pixels et traverse la plateforme
5. État onGround devient FALSE

**Détection :**
- Zone de collision : Y entre (plateforme.y - 8) et (plateforme.y + 4)
- Zone horizontale : X entre plateforme.x et (plateforme.x + largeur)

### 6. Plateformes Mouvantes

**Configuration :**
```c
platforms[i].type = PLATFORM_MOVING;
platforms[i].startX = 120;  // Position de départ
platforms[i].endX = 200;    // Position de fin
platforms[i].moveSpeed = 1; // Vitesse (pixels par frame)
platforms[i].direction = 1; // 1 = droite, -1 = gauche
```

**Comportement :**
- Se déplace horizontalement entre startX et endX
- Change automatiquement de direction aux extrémités
- Le joueur peut se tenir dessus et bouger avec
- Traversable comme les plateformes fixes

**Interaction joueur :**
- Le joueur suit la plateforme s'il est dessus
- On peut sauter depuis une plateforme en mouvement
- On peut descendre avec ↓ + A

### 7. Système de Tir

**Boule de Feu :**
- Déclenchement : Touche B
- Cooldown : 15 frames (environ 0.25 seconde)
- Vitesse : 4 pixels/frame
- Direction : selon l'orientation du joueur (mirroir)
- Maximum : 10 projectiles simultanés

**Lifecycle du projectile :**
1. Création au niveau du joueur
2. Déplacement horizontal constant
3. Destruction si sort de l'écran (-16 à 336 en X, -16 à 240 en Y)

## Système de Collision

### Types de Détection

**Sol (Ground) :**
- Vérifie si le joueur peut atterrir
- Pour plateformes SOLID : collision dans toute la hauteur
- Pour plateformes PASSTHROUGH : collision uniquement par le dessus

**Plafond (Ceiling) :**
- Empêche le joueur de monter à travers les plateformes solides
- Pas de collision avec les plateformes traversables
- Arrête le mouvement vertical ascendant

**Murs (Walls) :**
- Détection à gauche et à droite
- Seulement pour les plateformes SOLID
- Active le mode wall slide quand :
  - Joueur dans les airs
  - En contact avec le mur
  - Vitesse verticale positive (descente)

## Constantes Physiques

```c
PLAYER_SPEED         = 3.0    // Vitesse de déplacement
PLAYER_JUMP_FORCE    = -7.5   // Force du saut (négatif = vers le haut)
GRAVITY              = 0.4    // Accélération de la gravité
MAX_FALL_SPEED       = 8.0    // Vitesse de chute maximale
WALLSLIDE_SPEED      = 1.5    // Vitesse de glissement sur mur
WALLJUMP_X_FORCE     = 5.0    // Force horizontale du wall jump
WALLJUMP_Y_FORCE     = -7.0   // Force verticale du wall jump
FIRE_COOLDOWN        = 15     // Frames entre chaque tir
BULLET_SPEED         = 4      // Vitesse des projectiles
```

## États du Joueur

```c
typedef struct {
    fix32 x, y;           // Position
    fix32 vx, vy;         // Vélocité
    bool onGround;        // Sur le sol ?
    bool jumpPressed;     // A maintenu ?
    bool downPressed;     // ↓ maintenu ?
    bool onWall;          // Contre un mur ?
    s8 wallDir;           // -1 = gauche, 1 = droite, 0 = aucun
    bool mirroir;         // Orienté à gauche ?
    bool is_shooting;     // En train de tirer ?
    u8 action;            // Animation actuelle
    u16 anim_timer;       // Timer d'animation
    s16 health;           // Points de vie
} Player;
```

## Animations

| ID | Nom | Utilisation |
|----|-----|-------------|
| 0 | ANIM_IDLE | Au repos, sans mouvement |
| 1 | ANIM_WALK | En marchant |
| 2 | ANIM_CROUCH | Accroupi (↓ enfoncé) |
| 3 | ANIM_FIRE | En tirant une boule de feu |
| 4 | ANIM_JUMP | Dans les airs |
| 6 | ANIM_HIT | Touché par un ennemi |
| 7 | ANIM_SLIDE | Wall slide |

## Tips de Gameplay

1. **Montée de murs :** Utilisez le wall jump en alternance entre deux murs parallèles
2. **Plateformes mouvantes :** Anticipez le mouvement pour sauter au bon moment
3. **Descente rapide :** Sur une plateforme traversable, utilisez ↓ + A pour descendre rapidement
4. **Tir continu :** Le cooldown de 15 frames permet environ 4 tirs par seconde
5. **Wall slide contrôlé :** Maintenez la direction vers le mur pour rester collé

## Debug et Ajustements

Pour modifier les valeurs, éditez `src/player.c` et ajustez les constantes `#define` au début du fichier.

Pour ajouter des plateformes, éditez `src/levels.c` dans la fonction `level_init()`.

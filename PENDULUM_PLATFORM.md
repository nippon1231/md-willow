# Mouvement Pendulaire pour les Plateformes Mouvantes

## Description
Ce document décrit l'ajout du mouvement pendulaire pour les plateformes mouvantes dans le jeu.

## Modifications Effectuées

### 1. Configuration (`inc/config.h`)

Ajout de nouvelles constantes pour les plateformes pendulaires :

```c
#define TILE_PLATFORM_MOVING_PENDULUM 10  // Nouveau type de tile
#define PLATFORM_PENDULUM_LENGTH_SHORT 30
#define PLATFORM_PENDULUM_LENGTH_MEDIUM 50
#define PLATFORM_PENDULUM_LENGTH_LONG 70
#define PLATFORM_PENDULUM_ANGLE_MAX 60  // Angle maximum en degrés (de chaque côté)
```

### 2. Structure de Données (`res/levels.h`)

#### Nouveau type de mouvement :
```c
typedef enum {
    MOVE_HORIZONTAL,
    MOVE_VERTICAL,
    MOVE_CIRCULAR,
    MOVE_DIAGONAL,
    MOVE_PENDULUM  // Nouveau type
} PlatformMoveType;
```

#### Nouveaux champs dans la structure Platform :
```c
typedef struct Platform {
    // ... champs existants ...
    s16 pendulumLength;        // Longueur du pendule
    s16 pendulumPivotX;        // Point d'attache X du pendule
    s16 pendulumPivotY;        // Point d'attache Y du pendule
    fix32 angularVelocity;     // Vitesse angulaire
    s16 maxAngle;              // Angle maximum du pendule en unités SGDK
    // ...
} Platform;
```

### 3. Initialisation des Plateformes (`src/levels.c`)

Dans `level_init()`, ajout de la création de plateformes pendulaires :

```c
else if (tile == TILE_PLATFORM_MOVING_PENDULUM) {
    // Mouvement pendulaire
    platforms[platformIndex].moveType = MOVE_PENDULUM;
    platforms[platformIndex].pendulumLength = PLATFORM_PENDULUM_LENGTH_MEDIUM;
    platforms[platformIndex].pendulumPivotX = x * 8;
    platforms[platformIndex].pendulumPivotY = y * 8 - platforms[platformIndex].pendulumLength;
    // Convertir l'angle max en unités SGDK (1024 = 360°)
    platforms[platformIndex].maxAngle = (PLATFORM_PENDULUM_ANGLE_MAX * 1024) / 360;
    // Commencer à l'angle maximum (côté droit)
    platforms[platformIndex].angle = FIX32(platforms[platformIndex].maxAngle);
    platforms[platformIndex].angularVelocity = FIX32(0);
}
```

### 4. Mise à Jour du Mouvement (`src/levels.c`)

Dans `level_update()`, ajout de la physique du pendule :

```c
case MOVE_PENDULUM:
    // Mouvement pendulaire (simulation physique simplifiée)
    fix32 gravity = FIX32(0.15);
    fix32 dampening = FIX32(0.999); // Amortissement léger
    
    // Accélération angulaire = -g/L * sin(angle)
    s16 currentAngleInt = F32_toInt(p->angle);
    fix32 sinAngle = FIX32(sinFix16(currentAngleInt));
    fix32 angularAccel = fix32Mul(fix32Mul(-gravity, sinAngle), FIX32(100)) / p->pendulumLength;
    
    // Mettre à jour la vitesse angulaire
    p->angularVelocity = fix32Add(p->angularVelocity, angularAccel);
    p->angularVelocity = fix32Mul(p->angularVelocity, dampening);
    
    // Mettre à jour l'angle
    p->angle = fix32Add(p->angle, p->angularVelocity);
    
    // Calculer la position à partir du pivot et de l'angle
    currentAngleInt = F32_toInt(p->angle);
    p->x = p->pendulumPivotX + (sinFix16(currentAngleInt) * p->pendulumLength) / 256;
    p->y = p->pendulumPivotY + (cosFix16(currentAngleInt) * p->pendulumLength) / 256;
    break;
```

## Utilisation

### Dans l'Éditeur de Niveau (levelMap2)

Pour créer une plateforme pendulaire dans votre niveau, placez le tile `TILE_PLATFORM_MOVING_PENDULUM` (valeur 10) à la position souhaitée.

**Important :** La position du tile représente la position de départ de la plateforme. Le point d'attache (pivot) sera automatiquement placé au-dessus à une distance égale à `pendulumLength`.

### Paramètres Ajustables

Vous pouvez modifier ces constantes dans `inc/config.h` :

- **PLATFORM_PENDULUM_LENGTH_SHORT/MEDIUM/LONG** : Longueur du pendule (distance entre le pivot et la plateforme)
- **PLATFORM_PENDULUM_ANGLE_MAX** : Amplitude maximale du balancement en degrés

Dans le code (`src/levels.c`, fonction `level_init()`), vous pouvez aussi modifier :
- La longueur spécifique d'une plateforme : `platforms[i].pendulumLength = 40;`
- L'angle de départ : `platforms[i].angle = FIX32(0);` pour commencer au centre

### Physique du Pendule

La simulation utilise l'équation du pendule simple :
- **Accélération angulaire** : α = -(g/L) × sin(θ)
- **Amortissement** : Léger pour un mouvement naturel (0.999)
- **Gravité** : Réduite à 0.15 pour un mouvement adapté au jeu

## Caractéristiques

- ✅ Mouvement pendulaire réaliste basé sur la physique
- ✅ Pas de collision avec les murs (comme les plateformes circulaires)
- ✅ Traversable depuis le bas
- ✅ Emporte le joueur dans son mouvement
- ✅ Amortissement léger pour un mouvement naturel
- ✅ Configurable (longueur, amplitude, position du pivot)

## Notes Techniques

- Le système utilise les fonctions trigonométriques de SGDK (`sinFix16`, `cosFix16`)
- Les angles sont en unités SGDK (0-1024 = 0-360°)
- L'angle 0 correspond à la verticale vers le bas
- Les angles positifs vont vers la droite
- Le mouvement est calculé à chaque frame dans `level_update()`

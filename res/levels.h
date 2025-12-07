#ifndef _LEVELS_H_
#define _LEVELS_H_
#include <genesis.h>

#define MAX_PLATFORMS 10

// Types de plateformes
typedef enum {
    PLATFORM_SOLID,        // Plateforme solide
    PLATFORM_PASSTHROUGH,  // Plateforme traversable
    PLATFORM_MOVING        // Plateforme mouvante et traversable
} PlatformType;

// Types de mouvement pour les plateformes
typedef enum {
    MOVE_HORIZONTAL,       // Mouvement horizontal (gauche-droite)
    MOVE_VERTICAL,         // Mouvement vertical (haut-bas)
    MOVE_CIRCULAR,         // Mouvement circulaire
    MOVE_DIAGONAL          // Mouvement diagonal
} PlatformMoveType;

// Structure pour une plateforme
typedef struct Platform {
    s16 x, y;              // Position actuelle
    s16 lastX, lastY;      // Position précédente (pour calculer le déplacement)
    s16 width, height;     // Dimensions
    s16 startX, startY;    // Position de départ
    s16 endX, endY;        // Position de fin (pour horizontal/vertical/diagonal)
    s16 centerX, centerY;  // Centre de rotation (pour circulaire)
    s16 radius;            // Rayon (pour circulaire)
    fix32 angle;           // Angle actuel (pour circulaire)
    s16 moveSpeed;         // Vitesse de déplacement
    s16 direction;         // Direction actuelle (-1 ou 1)
    PlatformType type;
    PlatformMoveType moveType;
    bool active;
    Sprite* sprite;
} Platform;

extern Platform platforms[MAX_PLATFORMS];

void level_init();
void level_update();
u8 get_tile_at(s16 x, s16 y);
s16 level_check_ground(s16 x, s16 y);
s16 level_check_ceiling(s16 x, s16 y);
bool level_check_wall_left(s16 x, s16 y);
bool level_check_wall_right(s16 x, s16 y);
bool level_is_on_passthrough_platform(s16 x, s16 y);
Platform* level_get_platform_at(s16 x, s16 y);

#endif
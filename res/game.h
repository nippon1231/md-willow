#ifndef _RES_GAME_H_
#define _RES_GAME_H_
#include "player.h"
#include "bullets.h"
#define ANIM_IDLE  0
#define ANIM_WALK  1
#define ANIM_CROUCH  2
#define ANIM_FIRE  3
#define ANIM_JUMP  4
#define ANIM_DEATH  5
#define ANIM_HIT  6
#define MAX_BULLETS 10
#define MAX_ENEMY_BULLETS 1

// Structure de la caméra
typedef struct {
    s16 x, y;           // Position de la caméra (coin supérieur gauche)
    s16 targetX, targetY; // Position cible (suivre le joueur)
    s16 minX, maxX;     // Limites horizontales
    s16 minY, maxY;     // Limites verticales
} Camera;

typedef struct {
 // tableau de bullets
    bullets player_bullet[MAX_BULLETS];
    Enemy_bullet enemy_bullet[MAX_ENEMY_BULLETS];       
} GameState;

extern GameState game_state;
extern Player player;
extern Camera camera;
extern Map* bgMap;
extern u16 VDPTilesFilled;

// Fonctions de la caméra
void camera_init();
void camera_update();
void camera_center_on(s16 x, s16 y);

#endif // _RES_GAME_H_
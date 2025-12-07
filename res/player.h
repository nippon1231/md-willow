#include <genesis.h>
#include "inc/config.h"

#ifndef _RES_player_H_
#define _RES_player_H_

// Forward declaration
typedef struct Platform Platform;

#define ANIM_IDLE  0
#define ANIM_WALK  1
#define ANIM_CROUCH  2
#define ANIM_FIRE  3
#define ANIM_JUMP  4
#define ANIM_HIT  6
#define ANIM_SLIDE  7
// États du joueur
typedef struct {
    fix32 x, y;
    fix32 vx, vy;
    bool onGround;
    bool jumpPressed;
    bool downPressed;
    u8 jump_count; // nombre de sauts utilisés (0 au sol, 1 après premier saut, 2 après double saut)
    bool onWall; // est sur un mur
    s8 wallDir; // direction du mur (-1 = gauche, 1 = droite, 0 = pas de mur)
    bool mirroir;
    bool is_shooting;
    u8 action;
    u16 anim_timer;
    Sprite* sprite;
    Sprite* sprite_bullet;
    Sprite* sprite_playershoot;
    s16 health;
    Platform* currentPlatform; // Plateforme sur laquelle le joueur se trouve
} Player;

void player_init();
void player_update();
void player_handle_input();
void player_apply_physics();
void player_check_collisions();
void player_update_animation();

#endif // _RES_player_H_
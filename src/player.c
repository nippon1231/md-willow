#include <genesis.h>
#include "inc/config.h"
#include "res/game.h"
#include "res/player.h"
#include "res/bullets.h"
#include "res/levels.h"
#include "res/resources.h"

// Constantes de gameplay
#define PLAYER_SPEED FIX32(1.5)
#define PLAYER_JUMP_FORCE FIX32(-6.5)
#define PLAYER_GRAVITY FIX32(0.4)
#define PLAYER_MAX_FALL_SPEED FIX32(8.0)
#define WALLSLIDE_SPEED FIX32(1.5)
#define WALLJUMP_X_FORCE FIX32(2.5)  // Réduit de 5.0 à 2.5
#define WALLJUMP_Y_FORCE FIX32(-7.0)
#define FIRE_COOLDOWN 15
#define WALLJUMP_CONTROL_DELAY 2  // Frames sans contrôle après wall jump

static u16 fireCooldown = 0;
static u8 walljumpControlLock = 0;  // Compteur pour bloquer le contrôle après wall jump

void player_init() {
    // Initialisation de la position
    player.x = FIX32(40);
    player.y = FIX32(10);
    player.vx = FIX32(0);
    player.vy = FIX32(0);
    player.onGround = FALSE;
    player.jumpPressed = FALSE;
    player.downPressed = FALSE;
    player.jump_count = 0;
    player.onWall = FALSE;
    player.wallDir = 0;
    player.mirroir = FALSE;
    player.is_shooting = FALSE;
    player.action = ANIM_IDLE;
    player.anim_timer = 0;
    player.health = 100;
    player.currentPlatform = NULL;
    
    // Charger la palette du joueur (PAL2)
    PAL_setPalette(PAL2, palette_main.data, CPU);
    
    // Créer le sprite du joueur
    player.sprite = SPR_addSprite(&sprite_player, F32_toInt(player.x), F32_toInt(player.y), 
                                  TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    SPR_setAnim(player.sprite, ANIM_IDLE);
    
    fireCooldown = 0;
}

void player_handle_input() {
    u16 joy = JOY_readJoypad(JOY_1);
    
    // Déplacement horizontal
    player.vx = FIX32(0);
    
    if (joy & BUTTON_LEFT) {
        player.vx = -PLAYER_SPEED;
        player.mirroir = TRUE;
    } else if (joy & BUTTON_RIGHT) {
        player.vx = PLAYER_SPEED;
        player.mirroir = FALSE;
    }
    
    // Détection de la touche bas
    bool downCurrently = (joy & BUTTON_DOWN) != 0;
    player.downPressed = downCurrently;
    
    // Gestion du saut (touche A)
    bool jumpCurrently = (joy & BUTTON_A) != 0;
    
    // Saut normal ou descente de plateforme
    if (jumpCurrently && !player.jumpPressed) {
        // Descente de plateforme traversable : bas + saut
        if (player.downPressed && player.onGround) {
            // Vérifier si on est sur une plateforme traversable
            if (level_is_on_passthrough_platform(F32_toInt(player.x), F32_toInt(player.y))) {
                // Descendre à travers la plateforme
                player.y += FIX32(8);
                player.onGround = FALSE;
            }
        }
        // Wall jump - priorité sur le double saut
        else if (player.onWall && !player.onGround) {
            player.vy = WALLJUMP_Y_FORCE;
            player.onWall = FALSE;
            player.wallDir = 0;
            player.jump_count = 1; // Permet un double saut après le wall jump
            // Pas d'impulsion horizontale - le joueur contrôle sa direction
        }
        // Saut normal depuis le sol
        else if (player.onGround) {
            player.vy = PLAYER_JUMP_FORCE;
            player.onGround = FALSE;
            player.jump_count = 1; // Premier saut
        }
        // Double saut en l'air (seulement si pas en wallslide)
        else if (player.jump_count == 1 && !player.onGround && !player.onWall) {
            player.vy = PLAYER_JUMP_FORCE;
            player.jump_count = 2; // Deuxième saut
        }
    }
    player.jumpPressed = jumpCurrently;
    
    // Reset du compteur de sauts quand on touche le sol ou un mur
    if (player.onGround || player.onWall) {
        player.jump_count = 0;
    }
    
    // Tir de boule de feu (touche B)
    if ((joy & BUTTON_B) && fireCooldown == 0) {
        player.is_shooting = TRUE;
        bullets_spawn(F32_toInt(player.x), F32_toInt(player.y), player.mirroir);
        fireCooldown = FIRE_COOLDOWN;
    }
    
    if (fireCooldown > 0) {
        fireCooldown--;
    }
}

void player_apply_physics() {
    // Reset des états de mur au début de chaque frame
    player.onWall = FALSE;
    player.wallDir = 0;
    
    // Appliquer le mouvement de la plateforme si le joueur est dessus
    if (player.onGround && player.currentPlatform != NULL) {
        if (player.currentPlatform->type == PLATFORM_MOVING) {
            // Calculer le déplacement réel de la plateforme depuis la dernière frame
            s16 platformDeltaX = player.currentPlatform->x - player.currentPlatform->lastX;
            s16 platformDeltaY = player.currentPlatform->y - player.currentPlatform->lastY;
            
            // Déplacer le joueur avec la plateforme
            player.x += FIX32(platformDeltaX);
            player.y += FIX32(platformDeltaY);
        }
    }
    
    // Gravité
    if (!player.onGround) {
        // Si on est contre un mur et qu'on descend, wallslide
        if (player.onWall && player.vy > 0) {
            // Vitesse de glissement réduite
            player.vy = WALLSLIDE_SPEED;
        } else {
            // Gravité normale
            player.vy += PLAYER_GRAVITY;
            if (player.vy > PLAYER_MAX_FALL_SPEED) {
                player.vy = PLAYER_MAX_FALL_SPEED;
            }
        }
    }
    
    // Appliquer la vélocité horizontale avec vérification de collision
    if (player.vx != 0) {
        s16 nextX = F32_toInt(player.x + player.vx);
        s16 py = F32_toInt(player.y);
        
        // Vérifier collision avant de bouger
        bool blocked = FALSE;
        if (player.vx < 0) {
            // Déplacement vers la gauche
            if (level_check_wall_left(nextX - 4, py)) {
                blocked = TRUE;
                // Si on est en l'air et qu'on descend, activer wallslide
                if (!player.onGround && player.vy > 0) {
                    player.onWall = TRUE;
                    player.wallDir = -1;
                }
            }
        } else {
            // Déplacement vers la droite
            if (level_check_wall_right(nextX + 4, py)) {
                blocked = TRUE;
                // Si on est en l'air et qu'on descend, activer wallslide
                if (!player.onGround && player.vy > 0) {
                    player.onWall = TRUE;
                    player.wallDir = 1;
                }
            }
        }
        
        if (!blocked) {
            player.x += player.vx;
        }
    }
    
    // Appliquer la vélocité verticale
    player.y += player.vy;
    
    // Limites de la map (basées sur MAP_WIDTH)
    if (player.x < FIX32(8)) {
        player.x = FIX32(8);
    }
    // La map fait 145 tiles de large (145 * 8 = 1160 pixels)
    if (player.x > FIX32((MAP_WIDTH * 8) - 8)) {
        player.x = FIX32((MAP_WIDTH * 8) - 8);
    }
    
    // Limites verticales (basées sur MAP_HEIGHT)
    if (player.y < FIX32(8)) {
        player.y = FIX32(8);
    }
    // La map fait 40 tiles de haut (40 * 8 = 320 pixels)
    if (player.y > FIX32((MAP_HEIGHT * 8) - 8)) {
        player.y = FIX32((MAP_HEIGHT * 8) - 8);
    }
}

void player_check_collisions() {
    s16 px = F32_toInt(player.x);
    s16 py = F32_toInt(player.y);
    
    // Reset seulement les états qui ne sont pas gérés dans apply_physics
    player.onGround = FALSE;
    player.currentPlatform = NULL;
    // Ne pas reset onWall et wallDir ici car ils sont définis dans apply_physics
    
    // Vérifier collision avec le sol/plateformes
    if (player.vy >= 0) {  // Si on descend
        s16 groundY = level_check_ground(px, py + 16);
        if (groundY != -1 && py + 16 >= groundY) {
            player.y = FIX32(groundY - 16);
            player.vy = FIX32(0);
            player.onGround = TRUE;
            
            // Vérifier si on est sur une plateforme mouvante
            player.currentPlatform = level_get_platform_at(px, py + 16);
        }
    }
    
    // Vérifier collision avec plafond
    if (player.vy < 0) {
        s16 ceilY = level_check_ceiling(px, py);
        if (ceilY != -1 && py <= ceilY) {
            player.y = FIX32(ceilY);
            player.vy = FIX32(0);
        }
    }
}

void player_update_animation() {
    u8 newAnim = ANIM_IDLE;
    
    if (player.is_shooting) {
        newAnim = ANIM_FIRE;
        player.anim_timer++;
        if (player.anim_timer > 10) {
            player.is_shooting = FALSE;
            player.anim_timer = 0;
        }
    } else if (!player.onGround) {
        if (player.onWall) {
            newAnim = ANIM_SLIDE;  // Animation de wallslide
        } else {
            newAnim = ANIM_JUMP;
        }
    } else if (player.downPressed) {
        newAnim = ANIM_CROUCH;
    } else if (player.vx != 0) {
        newAnim = ANIM_WALK;
    } else {
        newAnim = ANIM_IDLE;
    }
    
    if (newAnim != player.action) {
        player.action = newAnim;
        SPR_setAnim(player.sprite, newAnim);
    }
    
    // Mettre à jour le sprite en tenant compte de la caméra
    s16 screenX = F32_toInt(player.x) - camera.x - 8;
    s16 screenY = F32_toInt(player.y) - camera.y - 16;
    SPR_setPosition(player.sprite, screenX, screenY);
    SPR_setHFlip(player.sprite, player.mirroir);
}

void player_update() {
    player_handle_input();
    player_apply_physics();
    player_check_collisions();
    player_update_animation();
}

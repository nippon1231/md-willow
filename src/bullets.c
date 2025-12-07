#include <genesis.h>
#include "inc/config.h"
#include "res/game.h"
#include "res/bullets.h"
#include "res/resources.h"

// Initialiser le système de projectiles
void bullets_init() {
    for (u8 i = 0; i < MAX_BULLETS; i++) {
        game_state.player_bullet[i].active = FALSE;
        game_state.player_bullet[i].sprite = NULL;
    }
}

// Créer un nouveau projectile
void bullets_spawn(s16 x, s16 y, bool mirrored) {
    // Trouver un slot libre
    for (u8 i = 0; i < MAX_BULLETS; i++) {
        if (!game_state.player_bullet[i].active) {
            // Initialiser le projectile
            game_state.player_bullet[i].x = FIX32(x);
            game_state.player_bullet[i].y = FIX32(y);
            game_state.player_bullet[i].mirrored = mirrored;
            game_state.player_bullet[i].active = TRUE;
            
            // Créer le sprite (vous devrez avoir une ressource de sprite de boule de feu)
            game_state.player_bullet[i].sprite = SPR_addSprite(&sprite_bullet, x, y, 
                                                                TILE_ATTR(PAL1, TRUE, FALSE, FALSE));
            SPR_setHFlip(game_state.player_bullet[i].sprite, mirrored);
            
            break;
        }
    }
}

// Mettre à jour tous les projectiles
void bullets_update() {
    for (u8 i = 0; i < MAX_BULLETS; i++) {
        if (!game_state.player_bullet[i].active) continue;
        
        bullets* b = &game_state.player_bullet[i];
        
        // Déplacer le projectile
        if (b->mirrored) {
            b->x -= FIX32(BULLET_SPEED);
        } else {
            b->x += FIX32(BULLET_SPEED);
        }
        
        s16 px = F32_toRoundedInt(b->x);
        s16 py = F32_toRoundedInt(b->y);
        
        // Vérifier si le projectile sort de la zone de jeu (pas de l'écran)
        if (px < camera.x - 32 || px > camera.x + SCREEN_W + 32 || 
            py < camera.y - 32 || py > camera.y + SCREEN_H + 32) {
            b->active = FALSE;
            if (b->sprite != NULL) {
                SPR_releaseSprite(b->sprite);
                b->sprite = NULL;
            }
            continue;
        }
        
        // Mettre à jour la position du sprite en tenant compte de la caméra
        if (b->sprite != NULL) {
            s16 screenX = px - camera.x;
            s16 screenY = py - camera.y;
            SPR_setPosition(b->sprite, screenX, screenY);
        }
    }
}

// Initialiser le système de projectiles ennemis
void enemy_bullets_init() {
    for (u8 i = 0; i < MAX_ENEMY_BULLETS; i++) {
        game_state.enemy_bullet[i].active = FALSE;
        game_state.enemy_bullet[i].sprite = NULL;
        game_state.enemy_bullet[i].isMoving = FALSE;
    }
}

// Créer un projectile ennemi
void enemy_bullets_spawn(s16 x, s16 y, s16 speed) {
    for (u8 i = 0; i < MAX_ENEMY_BULLETS; i++) {
        if (!game_state.enemy_bullet[i].active) {
            game_state.enemy_bullet[i].currentX = FIX32(x);
            game_state.enemy_bullet[i].currentY = FIX32(y);
            game_state.enemy_bullet[i].speed = FIX32(speed);
            game_state.enemy_bullet[i].active = TRUE;
            game_state.enemy_bullet[i].isMoving = FALSE;
            
            game_state.enemy_bullet[i].sprite = SPR_addSprite(&sprite_bullet, x, y,
                                                               TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
            break;
        }
    }
}

// Tirer un projectile ennemi vers une cible
void enemy_bullet_shoot(s32 x, s32 y, s32 targetX, s32 targetY, s16 speed) {
    for (u8 i = 0; i < MAX_ENEMY_BULLETS; i++) {
        if (!game_state.enemy_bullet[i].active) {
            Enemy_bullet* eb = &game_state.enemy_bullet[i];
            
            eb->currentX = FIX32(x);
            eb->currentY = FIX32(y);
            eb->targetX = FIX32(targetX);
            eb->targetY = FIX32(targetY);
            
            // Calculer la direction
            fix32 dx = eb->targetX - eb->currentX;
            fix32 dy = eb->targetY - eb->currentY;
            
            // Normaliser et appliquer la vitesse (approximation simple)
            fix32 absX = (dx < 0) ? -dx : dx;
            fix32 absY = (dy < 0) ? -dy : dy;
            fix32 maxDist = (absX > absY) ? absX : absY;
            
            if (maxDist > 0) {
                eb->vx = (dx * FIX32(speed)) / maxDist;
                eb->vy = (dy * FIX32(speed)) / maxDist;
            }
            
            eb->speed = FIX32(speed);
            eb->active = TRUE;
            eb->isMoving = TRUE;
            
            eb->sprite = SPR_addSprite(&sprite_bullet, x, y,
                                       TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
            break;
        }
    }
}

// Mettre à jour les projectiles ennemis
void enemy_bullets_update() {
    for (u8 i = 0; i < MAX_ENEMY_BULLETS; i++) {
        if (!game_state.enemy_bullet[i].active) continue;
        
        Enemy_bullet* eb = &game_state.enemy_bullet[i];
        
        if (eb->isMoving) {
            // Déplacer le projectile
            eb->currentX += eb->vx;
            eb->currentY += eb->vy;
            
            s16 px = F32_toRoundedInt(eb->currentX);
            s16 py = F32_toRoundedInt(eb->currentY);
            
            // Vérifier si le projectile sort de la zone de jeu
            if (px < camera.x - 32 || px > camera.x + SCREEN_W + 32 || 
                py < camera.y - 32 || py > camera.y + SCREEN_H + 32) {
                eb->active = FALSE;
                eb->isMoving = FALSE;
                if (eb->sprite != NULL) {
                    SPR_releaseSprite(eb->sprite);
                    eb->sprite = NULL;
                }
                continue;
            }
            
            // Mettre à jour la position du sprite en tenant compte de la caméra
            if (eb->sprite != NULL) {
                s16 screenX = px - camera.x;
                s16 screenY = py - camera.y;
                SPR_setPosition(eb->sprite, screenX, screenY);
            }
        }
    }
}

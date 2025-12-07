#include <genesis.h>
#include "inc/config.h"
#include "res/game.h"
#include "res/levels.h"
#include "res/resources.h"
#include "res/levl1.h"

Platform platforms[MAX_PLATFORMS];
Map* bgMap = NULL;

// Initialiser le niveau avec des plateformes
void level_init() {
    // Charger la palette du niveau (PAL0)
    PAL_setPalette(PAL0, palette_lvl.data, CPU);
    
    // Charger la palette des plateformes mouvantes (PAL1)
    PAL_setPalette(PAL1, palette_platform_moving.data, CPU);
    
    // Charger les tiles du niveau
    VDP_loadTileSet(&bga_tileset, TILE_USER_INDEX, DMA);
    
    // Créer et afficher la map avec MAP_create
    // Note: La map bga_map peut être plus petite que 145x40
    // MAP_create va créer une map de la taille de l'image source
    bgMap = MAP_create(&bga_map, BG_A, TILE_ATTR_FULL(PAL0, FALSE, FALSE, FALSE, TILE_USER_INDEX));
    
    // Réinitialiser toutes les plateformes
    for (u8 i = 0; i < MAX_PLATFORMS; i++) {
        platforms[i].active = FALSE;
        platforms[i].sprite = NULL;
    }
    
    // Créer les plateformes mouvantes à partir de levelMap2
    u8 platformIndex = 0;
    for (u16 y = 0; y < MAP_HEIGHT && platformIndex < MAX_PLATFORMS; y++) {
        for (u16 x = 0; x < MAP_WIDTH && platformIndex < MAX_PLATFORMS; x++) {
            s32 index = (s32)y * MAP_WIDTH + x;
            u8 tile = levelMap2[index];
            
            if (tile == TILE_PLATFORM_MOVING || tile == TILE_PLATFORM_MOVING_VERTICAL || 
                tile == TILE_PLATFORM_MOVING_CIRCULAR || tile == TILE_PLATFORM_MOVING_DIAGONAL) {
                
                // Créer une plateforme mouvante
                platforms[platformIndex].x = x * 8;
                platforms[platformIndex].y = y * 8;
                platforms[platformIndex].lastX = x * 8;
                platforms[platformIndex].lastY = y * 8;
                platforms[platformIndex].startX = x * 8;
                platforms[platformIndex].startY = y * 8;
                platforms[platformIndex].width = 32;
                platforms[platformIndex].height = 8;
                platforms[platformIndex].direction = 1;
                platforms[platformIndex].type = PLATFORM_MOVING;
                platforms[platformIndex].active = TRUE;
                
                // Variables de configuration par défaut (modifiables)
                s16 platformSpeed = PLATFORM_SPEED_MEDIUM;
                s16 platformDistance = PLATFORM_DISTANCE_MEDIUM;
                s16 platformRadius = PLATFORM_CIRCULAR_RADIUS_SMALL;
                
                // Définir le type de mouvement selon le tile
                if (tile == TILE_PLATFORM_MOVING) {
                    // Mouvement horizontal
                    platforms[platformIndex].moveType = MOVE_HORIZONTAL;
                    platforms[platformIndex].moveSpeed = platformSpeed;
                    platforms[platformIndex].startX = x * 8 - platformDistance;
                    platforms[platformIndex].endX = x * 8 + platformDistance;
                    platforms[platformIndex].endY = y * 8;
                } else if (tile == TILE_PLATFORM_MOVING_VERTICAL) {
                    // Mouvement vertical
                    platforms[platformIndex].moveType = MOVE_VERTICAL;
                    platforms[platformIndex].moveSpeed = platformSpeed;
                    platforms[platformIndex].endX = x * 8;
                    platforms[platformIndex].startY = y * 8 - platformDistance;
                    platforms[platformIndex].endY = y * 8 + platformDistance;
                } else if (tile == TILE_PLATFORM_MOVING_CIRCULAR) {
                    // Mouvement circulaire
                    platforms[platformIndex].moveType = MOVE_CIRCULAR;
                    platforms[platformIndex].moveSpeed = platformSpeed;
                    platforms[platformIndex].centerX = x * 8;
                    platforms[platformIndex].centerY = y * 8;
                    platforms[platformIndex].radius = platformRadius;
                    platforms[platformIndex].angle = FIX32(0);
                } else if (tile == TILE_PLATFORM_MOVING_DIAGONAL) {
                    // Mouvement diagonal
                    platforms[platformIndex].moveType = MOVE_DIAGONAL;
                    platforms[platformIndex].moveSpeed = platformSpeed;
                    platforms[platformIndex].startX = x * 8 - platformDistance;
                    platforms[platformIndex].startY = y * 8 - platformDistance;
                    platforms[platformIndex].endX = x * 8 + platformDistance;
                    platforms[platformIndex].endY = y * 8 + platformDistance;
                }
                
                // Créer le sprite
                platforms[platformIndex].sprite = SPR_addSprite(&sprite_platform_moving,
                    platforms[platformIndex].x, platforms[platformIndex].y,
                    TILE_ATTR(PAL1, FALSE, FALSE, FALSE));
                
                platformIndex++;
            }
        }
    }
    
    // Les collisions sont maintenant basées sur levelMap2 (145x40 tiles)
    // La map visuelle (bga_map) peut être différente
}

// Obtenir le type de tile à une position donnée
u8 get_tile_at(s16 x, s16 y) {
    // Convertir coordonnées pixel en coordonnées tile
    s16 tileX = x / 8;
    s16 tileY = y / 8;
    
    // Calculer l'index
    s32 index = (s32)tileY * MAP_WIDTH + tileX;
    
    // Vérifier si l'index est dans les limites du tableau
    if (index < 0 || index >= (MAP_WIDTH * MAP_HEIGHT)) {
        return TILE_EMPTY;
    }
    
    return levelMap2[index];
}

// Mettre à jour les plateformes mouvantes
void level_update() {
    for (u8 i = 0; i < MAX_PLATFORMS; i++) {
        if (platforms[i].active && platforms[i].type == PLATFORM_MOVING) {
            Platform* p = &platforms[i];
            
            // Sauvegarder la position actuelle pour calculer le déplacement
            p->lastX = p->x;
            p->lastY = p->y;
            
            // Sauvegarder pour collision
            s16 oldX = p->x;
            s16 oldY = p->y;
            
            // Déplacer la plateforme selon son type de mouvement
            switch (p->moveType) {
                case MOVE_HORIZONTAL:
                    // Mouvement horizontal
                    p->x += p->moveSpeed * p->direction;
                    
                    // Inverser la direction si on atteint les limites
                    if (p->x >= p->endX) {
                        p->x = p->endX;
                        p->direction = -1;
                    } else if (p->x <= p->startX) {
                        p->x = p->startX;
                        p->direction = 1;
                    }
                    break;
                    
                case MOVE_VERTICAL:
                    // Mouvement vertical
                    p->y += p->moveSpeed * p->direction;
                    
                    // Inverser la direction si on atteint les limites
                    if (p->y >= p->endY) {
                        p->y = p->endY;
                        p->direction = -1;
                    } else if (p->y <= p->startY) {
                        p->y = p->startY;
                        p->direction = 1;
                    }
                    break;
                    
                case MOVE_CIRCULAR:
                    // Mouvement circulaire
                    p->angle += FIX32(p->moveSpeed);
                    if (p->angle >= FIX32(1024)) {
                        p->angle -= FIX32(1024);
                    }
                    
                    // Calculer position sur le cercle (SGDK utilise 0-1024 pour un cercle complet)
                    s16 angleInt = F32_toInt(p->angle);
                    p->x = p->centerX + (cosFix16(angleInt) * p->radius) / 256;
                    p->y = p->centerY + (sinFix16(angleInt) * p->radius) / 256;
                    break;
                    
                case MOVE_DIAGONAL:
                    // Mouvement diagonal
                    p->x += p->moveSpeed * p->direction;
                    p->y += p->moveSpeed * p->direction;
                    
                    // Inverser la direction si on atteint les limites
                    if (p->x >= p->endX && p->y >= p->endY) {
                        p->x = p->endX;
                        p->y = p->endY;
                        p->direction = -1;
                    } else if (p->x <= p->startX && p->y <= p->startY) {
                        p->x = p->startX;
                        p->y = p->startY;
                        p->direction = 1;
                    }
                    break;
            }
            
            // Vérifier collision avec les murs (sauf pour circulaire)
            if (p->moveType != MOVE_CIRCULAR) {
                bool hitWall = FALSE;
                
                // Vérifier les bords de la plateforme
                for (s16 checkX = p->x; checkX <= p->x + p->width; checkX += 8) {
                    for (s16 checkY = p->y; checkY <= p->y + p->height; checkY += 8) {
                        u8 tile = get_tile_at(checkX, checkY);
                        if (tile == TILE_SOLID) {
                            hitWall = TRUE;
                            break;
                        }
                    }
                    if (hitWall) break;
                }
                
                // Si collision détectée, restaurer position et inverser direction
                if (hitWall) {
                    p->x = oldX;
                    p->y = oldY;
                    p->direction = -p->direction;
                }
            }
            
            // Mettre à jour la position du sprite
            if (p->sprite != NULL) {
                s16 screenX = p->x - camera.x;
                s16 screenY = p->y - camera.y;
                
                // Vérifier si la plateforme est visible à l'écran
                if (screenX >= -p->width && screenX <= SCREEN_W && 
                    screenY >= -p->height && screenY <= SCREEN_H) {
                    // Visible - afficher le sprite
                    SPR_setPosition(p->sprite, screenX, screenY);
                    SPR_setVisibility(p->sprite, VISIBLE);
                } else {
                    // Hors écran - cacher le sprite
                    SPR_setVisibility(p->sprite, HIDDEN);
                }
            }
        }
    }
}

// Vérifier s'il y a un sol sous le joueur (basé sur levelMap2)
s16 level_check_ground(s16 x, s16 y) {
    // D'abord vérifier les plateformes mouvantes
    for (u8 i = 0; i < MAX_PLATFORMS; i++) {
        if (!platforms[i].active) continue;
        
        Platform* p = &platforms[i];
        
        if (p->type == PLATFORM_MOVING) {
            if (x >= p->x && x <= p->x + p->width &&
                y >= p->y - 8 && y <= p->y + 4) {
                return p->y;
            }
        }
    }
    
    // Vérifier le tile directement sous les pieds du joueur
    s16 tileX = x / 8;
    s16 tileY = y / 8;
    
    // Calculer l'index
    s32 index = (s32)tileY * MAP_WIDTH + tileX;
    
    // Vérifier si l'index est dans les limites du tableau
    if (index < 0 || index >= (MAP_WIDTH * MAP_HEIGHT)) {
        return -1;
    }
    
    // Récupérer le tile
    u8 tile = levelMap2[index];
    
    if (tile == TILE_SOLID) {
        // Tile solide - retourner le haut du tile
        return tileY * 8;
    } else if (tile == TILE_PLATFORM) {
        // Plateforme traversable - retourner le haut du tile
        return tileY * 8;
    }
    
    return -1;
}

// Vérifier s'il y a un plafond au-dessus du joueur (basé sur levelMap2)
s16 level_check_ceiling(s16 x, s16 y) {
    // Vérifier le tile au-dessus de la tête du joueur
    u8 tile = get_tile_at(x, y - 4);
    
    if (tile == TILE_SOLID) {
        // Retourner le bas du tile
        s16 tileY = (y - 4) / 8;
        return (tileY + 1) * 8;
    }
    
    return -1;
}

// Vérifier s'il y a un mur à gauche (basé sur levelMap2)
bool level_check_wall_left(s16 x, s16 y) {
    // Vérifier collision avec les plateformes mouvantes
    for (u8 i = 0; i < MAX_PLATFORMS; i++) {
        if (!platforms[i].active) continue;
        
        Platform* p = &platforms[i];
        
        if (p->type == PLATFORM_MOVING) {
            // Vérifier si le joueur touche le côté droit de la plateforme
            if (x >= p->x + p->width - 4 && x <= p->x + p->width + 4 &&
                y >= p->y - 12 && y <= p->y + 8) {
                return TRUE;
            }
        }
    }
    
    // Vérifier plusieurs points sur la gauche du joueur
    for (s16 checkY = y - 12; checkY <= y + 4; checkY += 8) {
        u8 tile = get_tile_at(x - 4, checkY);
        if (tile == TILE_SOLID) {
            return TRUE;
        }
    }
    return FALSE;
}

// Vérifier s'il y a un mur à droite (basé sur levelMap2)
bool level_check_wall_right(s16 x, s16 y) {
    // Vérifier collision avec les plateformes mouvantes
    for (u8 i = 0; i < MAX_PLATFORMS; i++) {
        if (!platforms[i].active) continue;
        
        Platform* p = &platforms[i];
        
        if (p->type == PLATFORM_MOVING) {
            // Vérifier si le joueur touche le côté gauche de la plateforme
            if (x >= p->x - 4 && x <= p->x + 4 &&
                y >= p->y - 12 && y <= p->y + 8) {
                return TRUE;
            }
        }
    }
    
    // Vérifier plusieurs points sur la droite du joueur
    for (s16 checkY = y - 12; checkY <= y + 4; checkY += 8) {
        u8 tile = get_tile_at(x + 4, checkY);
        if (tile == TILE_SOLID) {
            return TRUE;
        }
    }
    return FALSE;
}

// Vérifier si le joueur est sur une plateforme traversable (basé sur levelMap2)
bool level_is_on_passthrough_platform(s16 x, s16 y) {
    // D'abord vérifier les plateformes mouvantes
    for (u8 i = 0; i < MAX_PLATFORMS; i++) {
        if (!platforms[i].active) continue;
        
        Platform* p = &platforms[i];
        
        if (p->type == PLATFORM_MOVING) {
            if (x >= p->x && x <= p->x + p->width &&
                y >= p->y - 8 && y <= p->y + 4) {
                return TRUE;
            }
        }
    }
    
    // Vérifier les tiles de plateforme
    u8 tile = get_tile_at(x, y + 8);
    return (tile == TILE_PLATFORM);
}

// Obtenir la plateforme mouvante sous le joueur
Platform* level_get_platform_at(s16 x, s16 y) {
    for (u8 i = 0; i < MAX_PLATFORMS; i++) {
        if (!platforms[i].active) continue;
        
        Platform* p = &platforms[i];
        
        if (p->type == PLATFORM_MOVING) {
            if (x >= p->x && x <= p->x + p->width &&
                y >= p->y - 8 && y <= p->y + 4) {
                return p;
            }
        }
    }
    return NULL;
}

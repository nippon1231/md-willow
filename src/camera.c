#include <genesis.h>
#include "inc/config.h"
#include "res/game.h"
#include "res/player.h"

// Initialiser la caméra
void camera_init() {
    camera.x = 0;
    camera.y = 0;
    camera.targetX = 0;
    camera.targetY = 0;
    
    // Définir les limites de la caméra
    camera.minX = 0;
    camera.minY = 0;
    
    // Forcer les limites pour une map de 145x40 tiles
    // La map fait 145 tiles de large (145 * 8 = 1160 pixels)
    // L'écran fait 320 pixels de large
    // Donc la caméra peut aller jusqu'à (1160 - 320) = 840
    camera.maxX = 840;
    camera.maxY = 96;
}

// Centrer la caméra sur une position
void camera_center_on(s16 x, s16 y) {
    // Centrer horizontalement
    camera.targetX = x - (SCREEN_W / 2);
    
    // Centrer verticalement
    camera.targetY = y - (SCREEN_H / 2);
    
    // Appliquer les limites
    if (camera.targetX < camera.minX) camera.targetX = camera.minX;
    if (camera.targetX > camera.maxX) camera.targetX = camera.maxX;
    if (camera.targetY < camera.minY) camera.targetY = camera.minY;
    if (camera.targetY > camera.maxY) camera.targetY = camera.maxY;
}

// Mettre à jour la caméra (suivre le joueur avec interpolation)
void camera_update() {
    // Centrer sur le joueur
    camera_center_on(F32_toInt(player.x), F32_toInt(player.y));
    
    // Mouvement immédiat de la caméra vers la cible
    camera.x = camera.targetX;
    camera.y = camera.targetY;
    
    // Alternative : Mouvement fluide avec interpolation
    // s16 dx = camera.targetX - camera.x;
    // s16 dy = camera.targetY - camera.y;
    // camera.x += dx / 8;
    // camera.y += dy / 8;
    
    // Mettre à jour le scrolling avec MAP_scrollTo
    if (bgMap != NULL) {
        MAP_scrollTo(bgMap, camera.x, camera.y);
    }
}

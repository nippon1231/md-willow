#include <genesis.h>
#include "inc/config.h"
#include "res/game.h"
#include "res/player.h"
#include "res/bullets.h"
#include "res/levels.h"
#include "res/resources.h"

GameState game_state;
Player player;
Camera camera;
u16 VDPTilesFilled = TILE_USER_INDEX;

int main() {
    // Initialisation VDP
    VDP_setScreenWidth320();
    VDP_setScreenHeight224();
    
    // Initialiser le moteur de sprites
    SPR_init();
    
    // Initialiser le système de jeu
    bullets_init();
    enemy_bullets_init();
    level_init();
    camera_init();
    player_init();
    
    // Boucle principale
    while(1) {
        // Mise à jour de la logique
        player_update();
        bullets_update();
        enemy_bullets_update();
        level_update();
        camera_update();
        
        
        // Mise à jour des sprites
        SPR_update();
        
        // Attendre la synchronisation verticale
        SYS_doVBlankProcess();
    }
    
    return 0;
}

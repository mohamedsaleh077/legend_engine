#include "boss.h"
#include "SDL3/SDL_log.h"
#include "items.h"
#include "player.h"
#include "../map/map.h"
#include "../dialogs/dialogs.h"
#include <stdlib.h>

Boss_t *bosses = NULL;
static SDL_Texture *player_info = NULL;
static SDL_Texture *boss_info = NULL;
static Boss_t boss = {0};

int init_bosses()
{
    bosses = SDL_malloc(5 * sizeof(Boss_t));
    
    if(!bosses) return 1;

    bosses[0] = (Boss_t){
        "Boss?",
        (SDL_FRect){4 * MAP_SPRITE_SIZE, 9*MAP_SPRITE_SIZE , 32, 32},
        (Static_Status_t){30, 5, 5, 5, 5, 5, 5}
    };

    return 0;
}

void build_battle_info(int boss_id){
    // build boss info
    char i_boss[32]; i_boss[0] = '\0';
    SDL_snprintf(i_boss, 32, "Name %s \n HP: %d", bosses[boss_id].name, bosses[boss_id].base.HP);
    boss_info = text2texture(i_boss, 200, NULL);

    // build player info
    char i_player[64]; i_player[0] = '\0';
    int atk = player->base.ATK + ((player->status.EQW == -1) ? 0 : item_list[player->status.EQW].status.ATK);
    int def = player->base.DEF + ((player->status.EQS == -1) ? 0 : item_list[player->status.EQW].status.DEF);
    SDL_snprintf(
        i_player, 32,
        "PLAYER\n HP: %d LCK: %d\nATK: %d DEF:%d", 
        player->status.CHP, player->base.LCK,
        atk, def 
    );
    player_info = text2texture(i_player, 200, NULL);
    boss = bosses[boss_id];
}

void rebuild_battle_info()
{
    // Destroy old one
    if(boss_info) SDL_DestroyTexture(boss_info); boss_info = NULL;
    if(player_info) SDL_DestroyTexture(player_info); player_info = NULL;

    // build boss info
    char i_boss[32]; i_boss[0] = '\0';
    SDL_snprintf(i_boss, 32, "Name %s \n HP: %d", boss.name, boss.base.HP);
    boss_info = text2texture(i_boss, 200, NULL);

    // build player info
    char i_player[64]; i_player[0] = '\0';
    int atk = player->base.ATK + ((player->status.EQW == -1) ? 0 : item_list[player->status.EQW].status.ATK);
    int def = player->base.DEF + ((player->status.EQS == -1) ? 0 : item_list[player->status.EQW].status.DEF);
    SDL_snprintf(
        i_player, 32,
        "PLAYER\n HP: %d LCK: %d\nATK: %d DEF:%d", 
        player->status.CHP, player->base.LCK,
        atk, def 
    );
    player_info = text2texture(i_player, 200, NULL);
}

void render_battel(int boss_id)
{
    if(!player_info || !boss_info) return;

    SDL_FRect dst, src;
    src = (SDL_FRect){0 * MAP_SPRITE_SIZE, 7* MAP_SPRITE_SIZE, 3*MAP_SPRITE_SIZE, 3*MAP_SPRITE_SIZE};
    dst = (SDL_FRect){0, 0, CAMERA_X_CELLS*MAP_CELL_SIZE, CAMERA_Y_CELLS*MAP_CELL_SIZE};
    SDL_RenderTexture(renderer, map_texture, &src, &dst);

    dst = (SDL_FRect){(CAMERA_X_CELLS - 10)*50, 200, 300, 300};
    SDL_RenderTexture(renderer, map_texture, &bosses[boss_id].sprite, &dst);
    src = (SDL_FRect){0, 0, 32, 32};
    dst = (SDL_FRect){(2)*50, 200, 300, 300};
    SDL_RenderTexture(renderer, map_texture, &src, &dst);
    
    dst = (SDL_FRect){(2)*50, 500, 200, TTF_GetFontLineSkip(font) * 2};
    SDL_RenderTexture(renderer, player_info, NULL, &dst);
    
    dst = (SDL_FRect){(CAMERA_X_CELLS - 10)*50, 500, 200, TTF_GetFontLineSkip(font) * 2};
    SDL_RenderTexture(renderer, boss_info, NULL, &dst);
}

void fight()
{
    if(current_screen != FIGHT || player->status.CHP <= 0){return;}

    int atk = player->base.ATK + ((player->status.EQW == -1) ? 0 : item_list[player->status.EQW].status.ATK);
    int def = player->base.DEF + ((player->status.EQS == -1) ? 0 : item_list[player->status.EQS].status.DEF);
    SDL_Log("Player ATK: %d, Player DEF: %d", atk, def);

    int luk_score = SDL_rand(player->base.LCK);
    int player_atk = (!luk_score ? 0 : luk_score) * (atk/2);
    int player_def = ((!luk_score ? 0 : luk_score) * (def/2)) / 2;
    SDL_Log("calc player atk: %d, def: %d", player_atk, player_def);

    int boss_luk = SDL_rand(boss.base.LCK);
    int comp_atk = (!boss_luk ? 0 : boss_luk) * (boss.base.ATK/2);
    int comp_def = ((!boss_luk ? 0 : boss_luk) * (boss.base.DEF/2)) / 2;
    SDL_Log("computer atk: %d, def: %d", comp_atk, comp_def);

    int player_taken_dmg = comp_atk - player_def;
    int comp_taken_dmg = player_atk - comp_def;
    SDL_Log("Player damage: %d, Comp Damage: %d", player_taken_dmg, comp_taken_dmg);
    
    SDL_FRect src = {0, 0, 32, 32};
    player->status.CHP -= player_taken_dmg;
    boss.base.HP -= (comp_taken_dmg <= 0) ? 1 : comp_taken_dmg;
    SDL_Log("New HP: player: %d, Comp: %d", player->status.CHP, boss.base.HP);

    if(player->status.CHP <= 0){
        SDL_Log("Player HP: %d", player->status.CHP);
        char *text = "Boss Win! You Dead! You will start from the begining!";
        redner_dialog_by_id(-1, &src, 0, text);
        current_screen = GAME;
        if(boss_info) SDL_DestroyTexture(boss_info); boss_info = NULL;
        if(player_info) SDL_DestroyTexture(player_info); player_info = NULL;
        free(player);
        player = NULL;
        init_player_struct();
    }else if(boss.base.HP <= 0){
        SDL_Log("Boss HP: %d", boss.base.HP);
        char *text = "Player Win!";
        redner_dialog_by_id(-1, &src, 0, text);
        current_screen = GAME;
        if(boss_info){ SDL_DestroyTexture(boss_info); boss_info = NULL;}
        if(player_info) {SDL_DestroyTexture(player_info); player_info = NULL;}

    }else{
        rebuild_battle_info();
    }
}
// Demo for GameDamageSystem State Machine
// This shows how to use the StateSmith generated state machine

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "GameDamageSystem.h"
#include "game_callbacks.h"

int main() {
    printf("╔══════════════════════════════════════╗\n");
    printf("║   Game Damage System Demo             ║\n");
    printf("║   Using StateSmith State Machine     ║\n");
    printf("╚══════════════════════════════════════╝\n\n");
    
    // Create and start state machine
    GameDamageSystem sm;
    GameDamageSystem_ctor(&sm);
    GameDamageSystem_start(&sm);
    
    print_game_state();
    
    // Simulate some gameplay
    printf("\n>>> PLAYER ATTACKS <<<\n");
    printf("Dispatching ATTACK event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_ATTACK);
    print_game_state();
    
    printf("\n>>> ATTACK COMPLETES <<<\n");
    printf("Dispatching ATTACK_DONE event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_ATTACK_DONE);
    print_game_state();
    
    printf("\n>>> PLAYER BLOCKS <<<\n");
    printf("Dispatching BLOCK event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_BLOCK);
    print_game_state();
    
    printf("\n>>> PLAYER STOPS BLOCKING <<<\n");
    printf("Dispatching UNBLOCK event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_UNBLOCK);
    print_game_state();
    
    printf("\n>>> ENEMY ATTACKS! <<<\n");
    take_damage(30);
    printf("Dispatching DAMAGE event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_DAMAGE);
    print_game_state();
    
    printf("\n>>> PLAYER RECOVERS FROM HIT STUN <<<\n");
    printf("Dispatching RECOVER event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_RECOVER);
    print_game_state();
    
    printf("\n>>> PLAYER USES HEALTH POTION <<<\n");
    printf("Dispatching USE_ITEM event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_USE_ITEM);
    print_game_state();
    
    printf("\n>>> HEALING COMPLETES <<<\n");
    printf("Dispatching HEAL_COMPLETE event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_HEAL_COMPLETE);
    print_game_state();
    
    printf("\n>>> PLAYER STUNNED BY ENEMY! <<<\n");
    printf("Dispatching STUN event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_STUN);
    print_game_state();
    
    printf("\n>>> STUN ENDS <<<\n");
    printf("Dispatching STUN_END event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_STUN_END);
    print_game_state();
    
    printf("\n>>> PLAYER DODGES <<<\n");
    printf("Dispatching DODGE event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_DODGE);
    print_game_state();
    
    printf("\n>>> DODGE COMPLETE <<<\n");
    printf("Dispatching DODGE_COMPLETE event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_DODGE_COMPLETE);
    print_game_state();
    
    // Simulate death
    printf("\n═══════════════════════════════════════\n");
    printf("!!! CRITICAL DAMAGE - PLAYER DIES !!!\n");
    printf("═══════════════════════════════════════\n");
    g_player_health = 0;
    printf("Dispatching DEATH event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_DEATH);
    print_game_state();
    
    printf("\n>>> DEATH ANIMATION COMPLETE <<<\n");
    printf("Dispatching ANIMATION_COMPLETE event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_ANIMATION_COMPLETE);
    print_game_state();
    
    printf("\n>>> PLAYER RESPAWNS <<<\n");
    printf("Dispatching RESPAWN event...\n");
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_RESPAWN);
    print_game_state();
    
    printf("\n>>> RESPAWN COMPLETE <<<\n");
    printf("Dispatching RESPAWN_COMPLETE event...\n");
    g_player_health = 100;
    GameDamageSystem_dispatch_event(&sm, GameDamageSystem_EventId_RESPAWN_COMPLETE);
    print_game_state();
    
    printf("\n╔══════════════════════════════════════╗\n");
    printf("║          DEMO COMPLETE!              ║\n");
    printf("╚══════════════════════════════════════╝\n");
    
    return 0;
}
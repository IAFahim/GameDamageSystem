// Game Damage System - Helper Functions Implementation
// These are the callback functions that the state machine calls

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "GameDamageSystem.h"

// Game state variables (would normally be in a game engine)
int g_player_health = 100;
int g_player_stamina = 100;
int g_hitstun_timer = 0;
int g_block_timer = 0;
int g_dodge_timer = 0;
int g_attack_timer = 0;
int g_heal_timer = 0;
int g_stun_timer = 0;
int g_respawn_timer = 0;
int g_death_animation_frame = 0;

// ============================================
// NORMAL State callbacks
// ============================================
void on_enter_normal() {
    printf("  | NORMAL: Entered normal stance\n");
}

void on_exit_normal() {
    printf("  | NORMAL: Exiting normal stance\n");
}

// ============================================
// HITSTUN State callbacks
// ============================================
void on_enter_hitstun() {
    g_hitstun_timer = 3;
    printf("  | HITSTUN: Stunned! Cannot act for %d seconds\n", g_hitstun_timer);
}

void on_exit_hitstun() {
    printf("  | HITSTUN: Recovered from stun\n");
}

void decrement_hitstun_timer() {
    if (g_hitstun_timer > 0) {
        g_hitstun_timer--;
        printf("  | HITSTUN: %d seconds remaining\n", g_hitstun_timer);
    }
}

// ============================================
// BLOCK State callbacks
// ============================================
void on_enter_block() {
    g_block_timer = 2;
    printf("  | BLOCK: Raised shield! Can block for %d seconds\n", g_block_timer);
}

void on_exit_block() {
    printf("  | BLOCK: Lowered shield\n");
}

void update_block_timer() {
    if (g_block_timer > 0) {
        g_block_timer--;
        printf("  | BLOCK: Block active, %d seconds remaining\n", g_block_timer);
    }
}

// ============================================
// DODGE State callbacks
// ============================================
void on_enter_dodge() {
    g_dodge_timer = 1;
    printf("  | DODGE: Rolling! Invulnerable during dodge\n");
    g_player_stamina -= 20;
}

void on_exit_dodge() {
    printf("  | DODGE: Finished roll\n");
}

void update_dodge_timer() {
    if (g_dodge_timer > 0) {
        g_dodge_timer--;
        if (g_dodge_timer == 0) {
            printf("  | DODGE: Dodge complete\n");
        }
    }
}

// ============================================
// ATTACK State callbacks
// ============================================
void on_enter_attack() {
    g_attack_timer = 2;
    printf("  | ATTACK: Wind up attack! Frame vulnerable\n");
}

void on_exit_attack() {
    printf("  | ATTACK: Attack finished\n");
}

void update_attack_timer() {
    if (g_attack_timer > 0) {
        g_attack_timer--;
        if (g_attack_timer > 0) {
            printf("  | ATTACK: Charging attack... %d frames\n", g_attack_timer);
        } else {
            printf("  | ATTACK: Attack ready!\n");
        }
    }
}

// ============================================
// INVULNERABLE State callbacks
// ============================================
void on_enter_invulnerable() {
    g_heal_timer = 3;
    printf("  | INVULNERABLE: Drinking potion! Cannot act\n");
}

void on_exit_invulnerable() {
    printf("  | INVULNERABLE: Healing complete\n");
}

void update_heal_timer() {
    if (g_heal_timer > 0) {
        g_heal_timer--;
        int heal_amount = (100 - g_player_health) / 3;
        g_player_health += heal_amount;
        if (g_player_health > 100) g_player_health = 100;
        printf("  | INVULNERABLE: Healing... +%d HP (now %d)\n", heal_amount, g_player_health);
    }
}

// ============================================
// STUNNED State callbacks
// ============================================
void on_enter_stunned() {
    g_stun_timer = 5;
    printf("  | STUNNED: Paralyzed! Cannot act for %d seconds\n", g_stun_timer);
}

void on_exit_stunned() {
    printf("  | STUNNED: Recovered from paralysis\n");
}

void update_stun_timer() {
    if (g_stun_timer > 0) {
        g_stun_timer--;
        printf("  | STUNNED: %d seconds remaining\n", g_stun_timer);
    }
}

// ============================================
// DEAD State callbacks
// ============================================
void start_death_animation() {
    g_death_animation_frame = 0;
    printf("  | DEAD: Playing death animation...\n");
}

void on_dead_idle() {
    printf("  | DEAD: Character lying defeated\n");
}

void start_respawn_timer() {
    g_respawn_timer = 5;
    printf("  | RESPAWN: Respawning in %d seconds...\n", g_respawn_timer);
}

void update_respawn_timer() {
    if (g_respawn_timer > 0) {
        g_respawn_timer--;
        printf("  | RESPAWN: %d seconds remaining\n", g_respawn_timer);
    }
}

// ============================================
// Game utility functions
// ============================================
void take_damage(int amount) {
    g_player_health -= amount;
    if (g_player_health < 0) g_player_health = 0;
    printf("  | DAMAGE: Took %d damage! Health: %d\n", amount, g_player_health);
}

void heal(int amount) {
    g_player_health += amount;
    if (g_player_health > 100) g_player_health = 100;
    printf("  | HEAL: Restored %d HP! Health: %d\n", amount, g_player_health);
}

int is_alive() {
    return g_player_health > 0;
}

void print_game_state() {
    printf("\n╔══════════════════════════════════════╗\n");
    printf("║  Player HP: %3d/100  Stamina: %3d/100  ║\n", g_player_health, g_player_stamina);
    printf("╚══════════════════════════════════════╝\n");
}
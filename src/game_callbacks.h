// Game Damage System - Helper Functions Header
#ifndef GAME_CALLBACKS_H
#define GAME_CALLBACKS_H

#include "GameDamageSystem.h"

// External game state
extern int g_player_health;
extern int g_player_stamina;
extern int g_hitstun_timer;
extern int g_block_timer;
extern int g_dodge_timer;
extern int g_attack_timer;
extern int g_heal_timer;
extern int g_stun_timer;
extern int g_respawn_timer;
extern int g_death_animation_frame;

// Normal state
void on_enter_normal();
void on_exit_normal();

// HitStun state
void on_enter_hitstun();
void on_exit_hitstun();
void decrement_hitstun_timer();

// Block state
void on_enter_block();
void on_exit_block();
void update_block_timer();

// Dodge state
void on_enter_dodge();
void on_exit_dodge();
void update_dodge_timer();

// Attack state
void on_enter_attack();
void on_exit_attack();
void update_attack_timer();

// Invulnerable state
void on_enter_invulnerable();
void on_exit_invulnerable();
void update_heal_timer();

// Stunned state
void on_enter_stunned();
void on_exit_stunned();
void update_stun_timer();

// Dead state
void start_death_animation();
void on_dead_idle();
void start_respawn_timer();
void update_respawn_timer();

// Utility functions
void take_damage(int amount);
void heal(int amount);
int is_alive();
void print_game_state();

#endif // GAME_CALLBACKS_H
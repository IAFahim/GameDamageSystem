// Auto-generated interface for GameDamageSystem callbacks
// This file is derived from the same PlantUML config that generates GameDamageSystem.cs

public interface IGameDamageSystemApi
{
    void on_enter_normal();
    void on_exit_normal();
    void on_enter_hitstun();
    void on_exit_hitstun();
    void decrement_hitstun_timer();
    void on_enter_block();
    void on_exit_block();
    void update_block_timer();
    void on_enter_dodge();
    void on_exit_dodge();
    void update_dodge_timer();
    void on_enter_attack();
    void on_exit_attack();
    void update_attack_timer();
    void on_enter_invulnerable();
    void on_exit_invulnerable();
    void update_heal_timer();
    void on_enter_stunned();
    void on_exit_stunned();
    void update_stun_timer();
    void start_death_animation();
    void on_dead_idle();
    void start_respawn_timer();
    void update_respawn_timer();
}
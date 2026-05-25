// Game Damage System - C# Demo
// Demonstrates using the StateSmith-generated state machine with callbacks

using System;

namespace GameDamageDemo;

public class GameCallbacks : GameDamageSystem.IGameDamageSystemApi
{
    public int PlayerHealth { get; set; } = 100;
    public int PlayerStamina { get; set; } = 100;
    private int _hitstunTimer;
    private int _blockTimer;
    private int _dodgeTimer;
    private int _attackTimer;
    private int _healTimer;
    private int _stunTimer;
    private int _respawnTimer;

    public void on_enter_normal() => Console.WriteLine("  | NORMAL: Entered normal stance");
    public void on_exit_normal() => Console.WriteLine("  | NORMAL: Exiting normal stance");

    public void on_enter_hitstun()
    {
        _hitstunTimer = 3;
        Console.WriteLine($"  | HITSTUN: Stunned! Cannot act for {_hitstunTimer} seconds");
    }
    public void on_exit_hitstun() => Console.WriteLine("  | HITSTUN: Recovered from stun");
    public void decrement_hitstun_timer()
    {
        if (_hitstunTimer > 0)
        {
            _hitstunTimer--;
            Console.WriteLine($"  | HITSTUN: {_hitstunTimer} seconds remaining");
        }
    }

    public void on_enter_block()
    {
        _blockTimer = 2;
        Console.WriteLine($"  | BLOCK: Raised shield! Can block for {_blockTimer} seconds");
    }
    public void on_exit_block() => Console.WriteLine("  | BLOCK: Lowered shield");
    public void update_block_timer()
    {
        if (_blockTimer > 0)
        {
            _blockTimer--;
            Console.WriteLine($"  | BLOCK: Block active, {_blockTimer} seconds remaining");
        }
    }

    public void on_enter_dodge()
    {
        _dodgeTimer = 1;
        Console.WriteLine("  | DODGE: Rolling! Invulnerable during dodge");
        PlayerStamina -= 20;
    }
    public void on_exit_dodge() => Console.WriteLine("  | DODGE: Finished roll");
    public void update_dodge_timer()
    {
        if (_dodgeTimer > 0)
        {
            _dodgeTimer--;
            if (_dodgeTimer == 0) Console.WriteLine("  | DODGE: Dodge complete");
        }
    }

    public void on_enter_attack()
    {
        _attackTimer = 2;
        Console.WriteLine("  | ATTACK: Wind up attack! Frame vulnerable");
    }
    public void on_exit_attack() => Console.WriteLine("  | ATTACK: Attack finished");
    public void update_attack_timer()
    {
        if (_attackTimer > 0)
        {
            _attackTimer--;
            if (_attackTimer > 0) Console.WriteLine($"  | ATTACK: Charging... {_attackTimer} frames");
            else Console.WriteLine("  | ATTACK: Attack ready!");
        }
    }

    public void on_enter_invulnerable()
    {
        _healTimer = 3;
        Console.WriteLine("  | INVULNERABLE: Drinking potion! Cannot act");
    }
    public void on_exit_invulnerable() => Console.WriteLine("  | INVULNERABLE: Healing complete");
    public void update_heal_timer()
    {
        if (_healTimer > 0)
        {
            _healTimer--;
            int healAmount = (100 - PlayerHealth) / 3;
            PlayerHealth += healAmount;
            if (PlayerHealth > 100) PlayerHealth = 100;
            Console.WriteLine($"  | INVULNERABLE: Healing... +{healAmount} HP (now {PlayerHealth})");
        }
    }

    public void on_enter_stunned()
    {
        _stunTimer = 5;
        Console.WriteLine($"  | STUNNED: Paralyzed! Cannot act for {_stunTimer} seconds");
    }
    public void on_exit_stunned() => Console.WriteLine("  | STUNNED: Recovered from paralysis");
    public void update_stun_timer()
    {
        if (_stunTimer > 0)
        {
            _stunTimer--;
            Console.WriteLine($"  | STUNNED: {_stunTimer} seconds remaining");
        }
    }

    public void start_death_animation() => Console.WriteLine("  | DEAD: Playing death animation...");
    public void on_dead_idle() => Console.WriteLine("  | DEAD: Character lying defeated");
    public void start_respawn_timer()
    {
        _respawnTimer = 5;
        Console.WriteLine($"  | RESPAWN: Respawning in {_respawnTimer} seconds...");
    }
    public void update_respawn_timer()
    {
        if (_respawnTimer > 0)
        {
            _respawnTimer--;
            Console.WriteLine($"  | RESPAWN: {_respawnTimer} seconds remaining");
        }
    }

    public void TakeDamage(int amount)
    {
        PlayerHealth -= amount;
        if (PlayerHealth < 0) PlayerHealth = 0;
        Console.WriteLine($"  | DAMAGE: Took {amount} damage! Health: {PlayerHealth}");
    }

    public void PrintState()
    {
        Console.WriteLine();
        Console.WriteLine("╔══════════════════════════════════════╗");
        Console.WriteLine($"║  Player HP: {PlayerHealth,3}/100  Stamina: {PlayerStamina,3}/100  ║");
        Console.WriteLine("╚══════════════════════════════════════╝");
        Console.WriteLine();
    }
}

public class Program
{
    static void Main(string[] args)
    {
        Console.WriteLine("╔══════════════════════════════════════╗");
        Console.WriteLine("║   Game Damage System Demo (C#)       ║");
        Console.WriteLine("║   Using StateSmith State Machine    ║");
        Console.WriteLine("╚══════════════════════════════════════╝");
        Console.WriteLine();

        var cb = new GameCallbacks();
        var sm = new GameDamageSystem(cb);
        sm.Start();

        cb.PrintState();

        Console.WriteLine(">>> PLAYER ATTACKS <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.ATTACK);
        cb.PrintState();

        Console.WriteLine(">>> ATTACK COMPLETES <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.ATTACK_DONE);
        cb.PrintState();

        Console.WriteLine(">>> PLAYER BLOCKS <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.BLOCK);
        cb.PrintState();

        Console.WriteLine(">>> PLAYER STOPS BLOCKING <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.UNBLOCK);
        cb.PrintState();

        Console.WriteLine(">>> ENEMY ATTACKS! <<<");
        cb.TakeDamage(30);
        sm.DispatchEvent(GameDamageSystem.EventId.DAMAGE);
        cb.PrintState();

        Console.WriteLine(">>> PLAYER RECOVERS <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.RECOVER);
        cb.PrintState();

        Console.WriteLine(">>> PLAYER USES POTION <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.USE_ITEM);
        cb.PrintState();

        Console.WriteLine(">>> HEALING COMPLETE <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.HEAL_COMPLETE);
        cb.PrintState();

        Console.WriteLine(">>> PLAYER STUNNED <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.STUN);
        cb.PrintState();

        Console.WriteLine(">>> STUN ENDS <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.STUN_END);
        cb.PrintState();

        Console.WriteLine(">>> PLAYER DODGES <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.DODGE);
        cb.PrintState();

        Console.WriteLine(">>> DODGE COMPLETE <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.DODGE_COMPLETE);
        cb.PrintState();

        Console.WriteLine();
        Console.WriteLine("═══════════════════════════════════════");
        Console.WriteLine("!!! CRITICAL DAMAGE - PLAYER DIES !!!");
        Console.WriteLine("═══════════════════════════════════════");
        cb.PlayerHealth = 0;
        sm.DispatchEvent(GameDamageSystem.EventId.DEATH);
        cb.PrintState();

        Console.WriteLine(">>> DEATH ANIMATION COMPLETE <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.ANIMATION_COMPLETE);
        cb.PrintState();

        Console.WriteLine(">>> PLAYER RESPAWNS <<<");
        sm.DispatchEvent(GameDamageSystem.EventId.RESPAWN);
        cb.PrintState();

        Console.WriteLine(">>> RESPAWN COMPLETE <<<");
        cb.PlayerHealth = 100;
        sm.DispatchEvent(GameDamageSystem.EventId.RESPAWN_COMPLETE);
        cb.PrintState();

        Console.WriteLine("╔══════════════════════════════════════╗");
        Console.WriteLine("║          DEMO COMPLETE!               ║");
        Console.WriteLine("╚══════════════════════════════════════╝");
    }
}
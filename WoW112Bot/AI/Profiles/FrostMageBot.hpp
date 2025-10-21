#pragma once

#include "../States/CombatState.hpp"
#include "../../Core/Objects/LocalPlayer.hpp"
#include "../../Core/Objects/WoWUnit.hpp"
#include "../../Core/Functions/WoWFunctions.hpp"
#include <chrono>

namespace WoW::AI::Profiles {

// Frost Mage spell IDs (these are examples - find real IDs for WoW 11.2)
namespace FrostMageSpells {
    constexpr uint32_t Frostbolt = 116; // Example ID
    constexpr uint32_t IceLance = 30455;
    constexpr uint32_t FrozenOrb = 84714;
    constexpr uint32_t IceBarrier = 11426;
    constexpr uint32_t Blink = 1953;
    constexpr uint32_t FrostNova = 122;
    constexpr uint32_t IcyVeins = 12472;
    constexpr uint32_t ConeOfCold = 120;
    constexpr uint32_t Flurry = 44614;
    constexpr uint32_t GlacialSpike = 199786;
}

// Frost Mage buff IDs
namespace FrostMageBuffs {
    constexpr uint32_t IceBarrier = 11426;
    constexpr uint32_t IcyVeins = 12472;
    constexpr uint32_t BrainFreeze = 190446; // Proc for free Flurry
    constexpr uint32_t FingersOfFrost = 44544; // Proc for Ice Lance
}

class FrostMageCombat : public States::CombatState {
public:
    explicit FrostMageCombat(std::shared_ptr<Objects::WoWUnit> target)
        : CombatState(std::move(target)) {}

    void OnEnter() override {
        CombatState::OnEnter();
        m_lastSpellCast = std::chrono::steady_clock::now();
    }

protected:
    void ExecuteCombatRotation(Objects::LocalPlayer& player, Objects::WoWUnit& target) override {
        auto& functions = Functions::WoWFunctions::Instance();

        // Check if we're already casting
        if (player.IsCasting()) {
            return;
        }

        // Ensure we're facing the target
        if (!player.IsFacing(target)) {
            // TODO: Face target
            return;
        }

        const float distance = player.DistanceTo(target);
        const float manaPercent = player.GetManaPercent();
        const float targetHealthPercent = target.GetHealthPercent();

        // Emergency defensive cooldowns
        if (player.GetHealthPercent() < 30.0f) {
            if (!player.HasBuff(FrostMageBuffs::IceBarrier) &&
                !IsSpellOnCooldown(FrostMageSpells::IceBarrier)) {
                functions.CastSpellByID(FrostMageSpells::IceBarrier);
                UpdateLastCast();
                return;
            }

            // Frost Nova if enemy is close
            if (distance < 10.0f && !IsSpellOnCooldown(FrostMageSpells::FrostNova)) {
                functions.CastSpellByID(FrostMageSpells::FrostNova);
                UpdateLastCast();
                return;
            }

            // Blink away if very close
            if (distance < 8.0f && !IsSpellOnCooldown(FrostMageSpells::Blink)) {
                functions.CastSpellByID(FrostMageSpells::Blink);
                UpdateLastCast();
                return;
            }
        }

        // Offensive cooldowns (if target has lots of HP)
        if (targetHealthPercent > 50.0f) {
            if (!player.HasBuff(FrostMageBuffs::IcyVeins) &&
                !IsSpellOnCooldown(FrostMageSpells::IcyVeins)) {
                functions.CastSpellByID(FrostMageSpells::IcyVeins);
                UpdateLastCast();
                return;
            }
        }

        // Use Frozen Orb on cooldown
        if (!IsSpellOnCooldown(FrostMageSpells::FrozenOrb)) {
            functions.CastSpellByID(FrostMageSpells::FrozenOrb);
            UpdateLastCast();
            return;
        }

        // Use Ice Lance if Fingers of Frost proc is active
        if (player.HasBuff(FrostMageBuffs::FingersOfFrost)) {
            functions.CastSpellByID(FrostMageSpells::IceLance);
            UpdateLastCast();
            return;
        }

        // Use Flurry if Brain Freeze proc is active
        if (player.HasBuff(FrostMageBuffs::BrainFreeze)) {
            functions.CastSpellByID(FrostMageSpells::Flurry);
            UpdateLastCast();
            return;
        }

        // Use Glacial Spike if at 5 icicles (TODO: check icicle count)
        // This would require reading a buff stack count

        // Cone of Cold if enemy is very close
        if (distance < 10.0f && !IsSpellOnCooldown(FrostMageSpells::ConeOfCold)) {
            functions.CastSpellByID(FrostMageSpells::ConeOfCold);
            UpdateLastCast();
            return;
        }

        // Default filler: Frostbolt
        if (manaPercent > 10.0f) {
            functions.CastSpellByID(FrostMageSpells::Frostbolt);
            UpdateLastCast();
        }
    }

private:
    bool IsSpellOnCooldown(uint32_t spellId) {
        // TODO: Implement proper cooldown tracking
        // For now, use simple time-based throttling
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - m_lastSpellCast).count();

        // Minimum delay between spell casts (prevent spam)
        return elapsed < 1000; // 1 second GCD approximation
    }

    void UpdateLastCast() {
        m_lastSpellCast = std::chrono::steady_clock::now();
    }

    std::chrono::steady_clock::time_point m_lastSpellCast;
};

// Main Frost Mage Bot class
class FrostMageBot {
public:
    FrostMageBot() = default;

    void Initialize() {
        m_stateMachine = std::make_unique<StateMachine>();
    }

    void Start() {
        // Push initial state (IdleState)
        m_stateMachine->PushState(std::make_unique<States::IdleState>());
        m_running = true;
    }

    void Stop() {
        m_running = false;
        m_stateMachine->Clear();
    }

    void Update() {
        if (!m_running) return;

        // Update state machine
        m_stateMachine->Update();

        // Check for target switching, etc.
        // This would be more sophisticated in production
    }

    [[nodiscard]] bool IsRunning() const { return m_running; }

private:
    std::unique_ptr<StateMachine> m_stateMachine;
    bool m_running{false};
};

} // namespace WoW::AI::Profiles

#pragma once

#include "../BotState.hpp"
#include "../../Core/Objects/ObjectManager.hpp"
#include "../../Core/Objects/LocalPlayer.hpp"
#include <memory>

namespace WoW::AI::States {

// Base combat state - override for specific class implementations
class CombatState : public BotState {
public:
    explicit CombatState(std::shared_ptr<Objects::WoWUnit> target)
        : m_target(std::move(target)) {}

    void OnEnter() override {
        m_combatStartTime = std::chrono::steady_clock::now();
    }

    void Update() override {
        auto player = Objects::ObjectManager::Instance().GetPlayer();
        if (!player) {
            PopState();
            return;
        }

        // Check if target is still valid
        if (!IsTargetValid()) {
            PopState();
            return;
        }

        // Execute combat rotation (override in derived classes)
        ExecuteCombatRotation(*player, *m_target);
    }

    [[nodiscard]] std::string_view GetName() const override {
        return "Combat";
    }

    [[nodiscard]] bool ShouldExit() const override {
        return !IsTargetValid();
    }

protected:
    // Override this in class-specific implementations
    virtual void ExecuteCombatRotation(Objects::LocalPlayer& player,
                                      Objects::WoWUnit& target) = 0;

    [[nodiscard]] bool IsTargetValid() const {
        if (!m_target || !m_target->IsValid()) return false;
        if (m_target->IsDead()) return false;
        if (m_target->IsTapped()) return false;
        return true;
    }

    [[nodiscard]] bool IsInMeleeRange() const {
        auto player = Objects::ObjectManager::Instance().GetPlayer();
        if (!player || !m_target) return false;
        return player->DistanceTo(*m_target) <= 5.0f;
    }

    [[nodiscard]] bool IsInSpellRange(float range) const {
        auto player = Objects::ObjectManager::Instance().GetPlayer();
        if (!player || !m_target) return false;
        return player->DistanceTo(*m_target) <= range;
    }

    std::shared_ptr<Objects::WoWUnit> m_target;
    std::chrono::steady_clock::time_point m_combatStartTime;
};

} // namespace WoW::AI::States

#pragma once

#include "../BotState.hpp"
#include "../../Core/Objects/ObjectManager.hpp"
#include <chrono>

namespace WoW::AI::States {

// Idle state - bot waits and looks for things to do
class IdleState : public BotState {
public:
    IdleState() = default;

    void OnEnter() override {
        m_enterTime = std::chrono::steady_clock::now();
    }

    void Update() override {
        auto& objMgr = Objects::ObjectManager::Instance();

        // Check if we need to refresh objects periodically
        auto now = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - m_lastRefresh).count();

        if (elapsed > 1000) { // Refresh every second
            objMgr.RefreshObjects();
            m_lastRefresh = now;
        }

        // Look for hostile units
        auto hostile = objMgr.GetClosestHostile();
        if (hostile && hostile->GetPosition().DistanceTo(
                objMgr.GetPlayer()->GetPosition()) < 40.0f) {
            // Transition to combat state
            // TransitionToCombat(hostile);
        }
    }

    void OnExit() override {
        // Cleanup if needed
    }

    [[nodiscard]] std::string_view GetName() const override {
        return "Idle";
    }

private:
    std::chrono::steady_clock::time_point m_enterTime;
    std::chrono::steady_clock::time_point m_lastRefresh;
};

} // namespace WoW::AI::States

#pragma once

#include "../BotState.hpp"
#include "../../Core/Objects/ObjectManager.hpp"
#include "../../Core/Navigation/PathFinder.hpp"
#include <memory>
#include <vector>

namespace WoW::AI::States {

// State for moving to a target
class MoveToTargetState : public BotState {
public:
    explicit MoveToTargetState(std::shared_ptr<Objects::WoWUnit> target, float range = 5.0f)
        : m_target(std::move(target))
        , m_desiredRange(range) {}

    void OnEnter() override {
        CalculatePath();
    }

    void Update() override {
        auto player = Objects::ObjectManager::Instance().GetPlayer();
        if (!player || !m_target || !m_target->IsValid()) {
            PopState();
            return;
        }

        const float distance = player->DistanceTo(*m_target);

        // Check if we're in range
        if (distance <= m_desiredRange) {
            PopState();
            return;
        }

        // Recalculate path if target moved significantly
        const float targetMovement = m_target->GetPosition().DistanceTo(m_lastTargetPosition);
        if (targetMovement > 5.0f) {
            CalculatePath();
        }

        // Follow the current path
        if (!m_path.empty()) {
            MoveAlongPath(*player);
        }
    }

    [[nodiscard]] std::string_view GetName() const override {
        return "MoveToTarget";
    }

private:
    void CalculatePath() {
        if (!m_target) return;

        auto player = Objects::ObjectManager::Instance().GetPlayer();
        if (!player) return;

        const auto startPos = player->GetPosition();
        const auto endPos = m_target->GetPosition();

        // TODO: Use navigation system to calculate path
        // For now, just store the end position
        m_path.clear();
        m_path.push_back(endPos);
        m_currentPathIndex = 0;
        m_lastTargetPosition = endPos;
    }

    void MoveAlongPath(Objects::LocalPlayer& player) {
        if (m_currentPathIndex >= m_path.size()) {
            m_path.clear();
            return;
        }

        const auto& waypoint = m_path[m_currentPathIndex];
        const float distance = player.GetPosition().DistanceTo(waypoint);

        // If we reached the waypoint, move to next
        if (distance < 2.0f) {
            m_currentPathIndex++;
            return;
        }

        // TODO: Send movement packet or use ClickToMove
        // This requires calling WoW functions via assembly
    }

    std::shared_ptr<Objects::WoWUnit> m_target;
    float m_desiredRange;
    std::vector<Objects::Position> m_path;
    size_t m_currentPathIndex{0};
    Objects::Position m_lastTargetPosition;
};

} // namespace WoW::AI::States

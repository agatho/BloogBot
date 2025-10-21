#pragma once

#include "WoWObject.hpp"
#include "WoWUnit.hpp"
#include "LocalPlayer.hpp"
#include "../Memory/MemoryManager.hpp"
#include <vector>
#include <memory>
#include <ranges>
#include <algorithm>
#include <generator> // C++23, or use custom coroutine

namespace WoW::Objects {

// Object manager using singleton pattern
class ObjectManager {
public:
    static ObjectManager& Instance() {
        static ObjectManager instance;
        return instance;
    }

    // Initialize and start object enumeration
    void Initialize() {
        m_memory = &Memory::MemoryManager::Instance();
        RefreshObjects();
    }

    // Refresh all objects from memory
    void RefreshObjects() {
        m_objects.clear();
        m_units.clear();
        m_players.clear();

        EnumerateObjects();
    }

    // Get local player
    [[nodiscard]] std::optional<LocalPlayer> GetPlayer() const {
        return LocalPlayer::Get();
    }

    // Get all objects
    [[nodiscard]] const std::vector<std::shared_ptr<WoWObject>>& GetObjects() const {
        return m_objects;
    }

    // Get all units
    [[nodiscard]] const std::vector<std::shared_ptr<WoWUnit>>& GetUnits() const {
        return m_units;
    }

    // Get current target
    [[nodiscard]] std::shared_ptr<WoWUnit> GetTarget() const {
        auto player = GetPlayer();
        if (!player) return nullptr;

        const auto targetGuid = player->GetTargetGUID();
        if (targetGuid == 0) return nullptr;

        auto it = std::ranges::find_if(m_units, [targetGuid](const auto& unit) {
            return unit->GetGUID() == targetGuid;
        });

        return it != m_units.end() ? *it : nullptr;
    }

    // Find units matching a predicate (using C++20 ranges)
    template<typename Predicate>
    [[nodiscard]] auto FindUnits(Predicate pred) const {
        return m_units | std::views::filter(pred);
    }

    // Get hostile units within range
    [[nodiscard]] std::vector<std::shared_ptr<WoWUnit>> GetHostileUnitsInRange(float range) const {
        std::vector<std::shared_ptr<WoWUnit>> result;

        auto player = GetPlayer();
        if (!player) return result;

        const auto playerPos = player->GetPosition();

        for (const auto& unit : m_units) {
            if (unit->CanAttack() &&
                unit->GetPosition().DistanceTo(playerPos) <= range) {
                result.push_back(unit);
            }
        }

        // Sort by distance
        std::ranges::sort(result, [&playerPos](const auto& a, const auto& b) {
            return a->GetPosition().DistanceTo(playerPos) <
                   b->GetPosition().DistanceTo(playerPos);
        });

        return result;
    }

    // Get closest hostile unit
    [[nodiscard]] std::shared_ptr<WoWUnit> GetClosestHostile() const {
        auto player = GetPlayer();
        if (!player) return nullptr;

        const auto playerPos = player->GetPosition();
        std::shared_ptr<WoWUnit> closest = nullptr;
        float minDistance = std::numeric_limits<float>::max();

        for (const auto& unit : m_units) {
            if (!unit->CanAttack()) continue;

            const float distance = unit->GetPosition().DistanceTo(playerPos);
            if (distance < minDistance) {
                minDistance = distance;
                closest = unit;
            }
        }

        return closest;
    }

private:
    ObjectManager() = default;
    ~ObjectManager() = default;
    ObjectManager(const ObjectManager&) = delete;
    ObjectManager& operator=(const ObjectManager&) = delete;

    // Enumerate all visible objects
    void EnumerateObjects() {
        // Method 1: Direct memory enumeration
        // This is the pattern from BloogBot - walk the object linked list

        uintptr_t currentObj = m_memory->Read<uintptr_t>(
            Offsets::ObjectManager::FirstObject).value_or(0);

        while (currentObj && currentObj != 0) {
            auto objType = m_memory->Read<uint32_t>(
                currentObj + Offsets::ObjectManager::ObjectType).value_or(0);

            switch (static_cast<ObjectType>(objType)) {
                case ObjectType::Unit: {
                    auto unit = std::make_shared<WoWUnit>(currentObj);
                    if (unit->IsValid()) {
                        m_units.push_back(unit);
                        m_objects.push_back(unit);
                    }
                    break;
                }
                case ObjectType::Player: {
                    // Players are also units in WoW
                    auto unit = std::make_shared<WoWUnit>(currentObj);
                    if (unit->IsValid()) {
                        m_units.push_back(unit);
                        m_players.push_back(unit);
                        m_objects.push_back(unit);
                    }
                    break;
                }
                case ObjectType::GameObject:
                case ObjectType::Item:
                case ObjectType::Container: {
                    auto obj = std::make_shared<WoWObject>(currentObj);
                    if (obj->IsValid()) {
                        m_objects.push_back(obj);
                    }
                    break;
                }
                default:
                    break;
            }

            // Get next object
            currentObj = m_memory->Read<uintptr_t>(
                currentObj + Offsets::ObjectManager::NextObject).value_or(0);
        }
    }

    // Method 2: Using function hooking (more advanced)
    // You would hook EnumerateVisibleObjects and capture objects during enumeration
    // This requires assembly hooks which we'll implement later

    Memory::MemoryManager* m_memory{nullptr};
    std::vector<std::shared_ptr<WoWObject>> m_objects;
    std::vector<std::shared_ptr<WoWUnit>> m_units;
    std::vector<std::shared_ptr<WoWUnit>> m_players;
};

} // namespace WoW::Objects

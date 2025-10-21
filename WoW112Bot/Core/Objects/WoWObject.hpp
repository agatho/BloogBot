#pragma once

#include "../Memory/MemoryManager.hpp"
#include "../Memory/Offsets.hpp"
#include <cstdint>
#include <string>
#include <cmath>

namespace WoW::Objects {

// Position structure with C++20 spaceship operator
struct Position {
    float x{0.0f};
    float y{0.0f};
    float z{0.0f};

    auto operator<=>(const Position&) const = default;

    [[nodiscard]] float DistanceTo(const Position& other) const noexcept {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return std::sqrt(dx * dx + dy * dy + dz * dz);
    }

    [[nodiscard]] float Distance2D(const Position& other) const noexcept {
        const float dx = x - other.x;
        const float dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};

// Object types matching WoW's internal types
enum class ObjectType : uint32_t {
    Object = 0,
    Item = 1,
    Container = 2,
    Unit = 3,
    Player = 4,
    GameObject = 5,
    DynamicObject = 6,
    Corpse = 7
};

// Base class for all WoW objects
class WoWObject {
public:
    explicit WoWObject(uintptr_t baseAddress)
        : m_baseAddress(baseAddress)
        , m_memory(Memory::MemoryManager::Instance()) {}

    virtual ~WoWObject() = default;

    // Prevent copying, allow moving
    WoWObject(const WoWObject&) = delete;
    WoWObject& operator=(const WoWObject&) = delete;
    WoWObject(WoWObject&&) = default;
    WoWObject& operator=(WoWObject&&) = default;

    [[nodiscard]] uintptr_t GetAddress() const noexcept { return m_baseAddress; }

    [[nodiscard]] uint64_t GetGUID() const {
        auto guid = m_memory.Read<uint64_t>(m_baseAddress + Offsets::Descriptors::GUID);
        return guid.value_or(0);
    }

    [[nodiscard]] ObjectType GetObjectType() const {
        auto type = m_memory.Read<uint32_t>(m_baseAddress + Offsets::ObjectManager::ObjectType);
        return static_cast<ObjectType>(type.value_or(0));
    }

    [[nodiscard]] Position GetPosition() const {
        Position pos;

        auto x = m_memory.Read<float>(m_baseAddress + Offsets::Player::Position_X);
        auto y = m_memory.Read<float>(m_baseAddress + Offsets::Player::Position_Y);
        auto z = m_memory.Read<float>(m_baseAddress + Offsets::Player::Position_Z);

        if (x) pos.x = *x;
        if (y) pos.y = *y;
        if (z) pos.z = *z;

        return pos;
    }

    [[nodiscard]] float GetRotation() const {
        auto rotation = m_memory.Read<float>(m_baseAddress + Offsets::Player::Rotation);
        return rotation.value_or(0.0f);
    }

    [[nodiscard]] bool IsValid() const noexcept {
        return m_baseAddress != 0 && GetGUID() != 0;
    }

    [[nodiscard]] float DistanceTo(const WoWObject& other) const {
        return GetPosition().DistanceTo(other.GetPosition());
    }

protected:
    uintptr_t m_baseAddress;
    Memory::MemoryManager& m_memory;
};

// Concept for WoW objects
template<typename T>
concept WoWObjectDerived = std::is_base_of_v<WoWObject, T>;

} // namespace WoW::Objects

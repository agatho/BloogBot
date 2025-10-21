#pragma once

#include "WoWUnit.hpp"
#include "../Memory/MemoryManager.hpp"
#include <vector>
#include <string>

namespace WoW::Objects {

enum class Class : uint8_t {
    None = 0,
    Warrior = 1,
    Paladin = 2,
    Hunter = 3,
    Rogue = 4,
    Priest = 5,
    DeathKnight = 6,
    Shaman = 7,
    Mage = 8,
    Warlock = 9,
    Monk = 10,
    Druid = 11,
    DemonHunter = 12,
    Evoker = 13
};

enum class PowerType : uint8_t {
    Mana = 0,
    Rage = 1,
    Focus = 2,
    Energy = 3,
    ComboPoints = 4,
    Runes = 5,
    RunicPower = 6,
    SoulShards = 7,
    LunarPower = 8,
    HolyPower = 9,
    Maelstrom = 11,
    Insanity = 13,
    Fury = 17,
    Pain = 18
};

struct Spell {
    uint32_t id{0};
    std::string name;
    uint32_t cooldown{0};
    uint32_t manaCost{0};
    float range{0.0f};
    float castTime{0.0f};
};

class LocalPlayer : public WoWUnit {
public:
    explicit LocalPlayer(uintptr_t baseAddress) : WoWUnit(baseAddress) {}

    // Static method to get the local player instance
    [[nodiscard]] static std::optional<LocalPlayer> Get() {
        auto& memory = Memory::MemoryManager::Instance();
        auto playerBase = memory.Read<uintptr_t>(Offsets::Player::LocalPlayerBase);

        if (!playerBase || *playerBase == 0) {
            return std::nullopt;
        }

        return LocalPlayer(*playerBase);
    }

    [[nodiscard]] Class GetClass() const {
        // TODO: Find class offset for WoW 11.2
        return Class::None;
    }

    [[nodiscard]] PowerType GetPowerType() const {
        // TODO: Find power type offset
        return PowerType::Mana;
    }

    [[nodiscard]] uint32_t GetMana() const {
        return GetPowerType() == PowerType::Mana ? GetPower() : 0;
    }

    [[nodiscard]] uint32_t GetMaxMana() const {
        return GetPowerType() == PowerType::Mana ? GetMaxPower() : 0;
    }

    [[nodiscard]] float GetManaPercent() const {
        return GetPowerType() == PowerType::Mana ? GetPowerPercent() : 0.0f;
    }

    [[nodiscard]] uint32_t GetRage() const {
        return GetPowerType() == PowerType::Rage ? GetPower() : 0;
    }

    [[nodiscard]] uint32_t GetEnergy() const {
        return GetPowerType() == PowerType::Energy ? GetPower() : 0;
    }

    [[nodiscard]] uint32_t GetExperience() const {
        // TODO: Find XP offset
        return 0;
    }

    [[nodiscard]] bool IsMoving() const {
        // TODO: Implement movement detection
        // Can check if position changed recently or read movement flags
        return false;
    }

    [[nodiscard]] bool IsMounted() const {
        return HasUnitFlag(UnitFlags::Mounted);
    }

    [[nodiscard]] bool IsInGroup() const {
        // TODO: Implement group detection
        return false;
    }

    [[nodiscard]] bool IsInRaid() const {
        // TODO: Implement raid detection
        return false;
    }

    // Check if spell is on cooldown
    [[nodiscard]] bool IsSpellOnCooldown(uint32_t spellId) const {
        // TODO: Implement spell cooldown checking
        // This requires reading the spell cooldown tables
        return false;
    }

    // Check if spell is known/learned
    [[nodiscard]] bool KnowsSpell(uint32_t spellId) const {
        // TODO: Implement spell book checking
        return false;
    }

    // Get current casting spell
    [[nodiscard]] uint32_t GetCastingSpellId() const {
        auto spellId = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Player::CastingSpellID);
        return spellId.value_or(0);
    }

    // Get current channeling spell
    [[nodiscard]] uint32_t GetChannelingSpellId() const {
        auto spellId = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Player::ChannelingSpellID);
        return spellId.value_or(0);
    }

    // Check if player is facing target
    [[nodiscard]] bool IsFacing(const WoWObject& target, float tolerance = 3.14159f / 4) const {
        const auto myPos = GetPosition();
        const auto targetPos = target.GetPosition();

        const float dx = targetPos.x - myPos.x;
        const float dy = targetPos.y - myPos.y;
        const float angle = std::atan2(dy, dx);
        const float rotation = GetRotation();

        float diff = std::abs(angle - rotation);
        if (diff > 3.14159f) diff = 2 * 3.14159f - diff;

        return diff <= tolerance;
    }

    // Get available spells
    [[nodiscard]] std::vector<Spell> GetSpells() const {
        std::vector<Spell> spells;
        // TODO: Implement spell enumeration
        return spells;
    }
};

} // namespace WoW::Objects

#pragma once

#include "WoWObject.hpp"
#include <vector>
#include <optional>

namespace WoW::Objects {

enum class UnitFlags : uint32_t {
    None = 0x00000000,
    ServerControlled = 0x00000001,
    NonAttackable = 0x00000002,
    RemoveClientControl = 0x00000004,
    PlayerControlled = 0x00000008,
    Rename = 0x00000010,
    Preparation = 0x00000020,
    Unk6 = 0x00000040,
    NotAttackable1 = 0x00000080,
    ImmuneToPC = 0x00000100,
    ImmuneToNPC = 0x00000200,
    Looting = 0x00000400,
    PetInCombat = 0x00000800,
    PvPFlagged = 0x00001000,
    Silenced = 0x00002000,
    Dead = 0x00004000,
    Tapped = 0x00008000,
    Stunned = 0x00010000,
    InCombat = 0x00080000,
    TaxiFlight = 0x00100000,
    Disarmed = 0x00200000,
    Confused = 0x00400000,
    Fleeing = 0x00800000,
    Possessed = 0x01000000,
    NotSelectable = 0x02000000,
    Skinnable = 0x04000000,
    Mounted = 0x08000000,
    Dazed = 0x20000000,
};

enum class CreatureType : uint8_t {
    Unknown = 0,
    Beast = 1,
    Dragon = 2,
    Demon = 3,
    Elemental = 4,
    Giant = 5,
    Undead = 6,
    Humanoid = 7,
    Critter = 8,
    Mechanical = 9,
    NotSpecified = 10,
    Totem = 11,
    NonCombatPet = 12,
    GasCloud = 13
};

struct Buff {
    uint32_t spellId{0};
    uint32_t duration{0};
    uint32_t expirationTime{0};
};

class WoWUnit : public WoWObject {
public:
    explicit WoWUnit(uintptr_t baseAddress) : WoWObject(baseAddress) {}

    [[nodiscard]] uint32_t GetHealth() const {
        auto health = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Unit::Health);
        return health.value_or(0);
    }

    [[nodiscard]] uint32_t GetMaxHealth() const {
        auto maxHealth = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Unit::MaxHealth);
        return maxHealth.value_or(1);
    }

    [[nodiscard]] float GetHealthPercent() const {
        const auto max = GetMaxHealth();
        if (max == 0) return 0.0f;
        return (static_cast<float>(GetHealth()) / static_cast<float>(max)) * 100.0f;
    }

    [[nodiscard]] uint32_t GetPower() const {
        auto power = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Unit::Power);
        return power.value_or(0);
    }

    [[nodiscard]] uint32_t GetMaxPower() const {
        auto maxPower = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Unit::MaxPower);
        return maxPower.value_or(1);
    }

    [[nodiscard]] float GetPowerPercent() const {
        const auto max = GetMaxPower();
        if (max == 0) return 0.0f;
        return (static_cast<float>(GetPower()) / static_cast<float>(max)) * 100.0f;
    }

    [[nodiscard]] uint32_t GetLevel() const {
        auto level = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Unit::Level);
        return level.value_or(0);
    }

    [[nodiscard]] UnitFlags GetUnitFlags() const {
        auto flags = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Unit::Flags);
        return static_cast<UnitFlags>(flags.value_or(0));
    }

    [[nodiscard]] bool HasUnitFlag(UnitFlags flag) const {
        return (static_cast<uint32_t>(GetUnitFlags()) & static_cast<uint32_t>(flag)) != 0;
    }

    [[nodiscard]] bool IsDead() const {
        return HasUnitFlag(UnitFlags::Dead) || GetHealth() == 0;
    }

    [[nodiscard]] bool IsInCombat() const {
        return HasUnitFlag(UnitFlags::InCombat);
    }

    [[nodiscard]] bool IsTapped() const {
        return HasUnitFlag(UnitFlags::Tapped);
    }

    [[nodiscard]] bool IsTargetable() const {
        return !HasUnitFlag(UnitFlags::NotSelectable) &&
               !HasUnitFlag(UnitFlags::NotAttackable1);
    }

    [[nodiscard]] uint64_t GetTargetGUID() const {
        auto targetGuid = m_memory.Read<uint64_t>(m_baseAddress + Offsets::Player::TargetGUID);
        return targetGuid.value_or(0);
    }

    [[nodiscard]] bool IsCasting() const {
        auto castingSpellId = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Player::CastingSpellID);
        auto channelingSpellId = m_memory.Read<uint32_t>(m_baseAddress + Offsets::Player::ChannelingSpellID);
        return (castingSpellId && *castingSpellId != 0) ||
               (channelingSpellId && *channelingSpellId != 0);
    }

    // Check if unit has a specific buff
    [[nodiscard]] bool HasBuff(uint32_t spellId) const {
        // TODO: Implement buff enumeration
        // This requires finding the buff array structure in memory
        return false;
    }

    // Get all active buffs
    [[nodiscard]] std::vector<Buff> GetBuffs() const {
        std::vector<Buff> buffs;
        // TODO: Implement buff reading
        // Structure varies by WoW version
        return buffs;
    }

    [[nodiscard]] bool IsHostile() const {
        // TODO: Implement faction checking
        // This requires reading faction templates and comparing with player
        return false;
    }

    [[nodiscard]] bool IsFriendly() const {
        return !IsHostile();
    }

    [[nodiscard]] bool CanAttack() const {
        return IsTargetable() && !IsDead() && IsHostile() && !IsTapped();
    }
};

} // namespace WoW::Objects

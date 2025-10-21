#pragma once

#include <cstdint>

namespace WoW::Offsets {

// These are placeholder values - you'll need to find real offsets for WoW 11.2
// Use tools like Cheat Engine, ReClass.NET, or IDA Pro to discover these

namespace Player {
    constexpr uintptr_t LocalPlayerBase = 0x00000000; // TODO: Find this
    constexpr uintptr_t Position_X = 0x00;
    constexpr uintptr_t Position_Y = 0x04;
    constexpr uintptr_t Position_Z = 0x08;
    constexpr uintptr_t Rotation = 0x0C;
    constexpr uintptr_t Health = 0x00;
    constexpr uintptr_t MaxHealth = 0x00;
    constexpr uintptr_t Mana = 0x00;
    constexpr uintptr_t MaxMana = 0x00;
    constexpr uintptr_t Level = 0x00;
    constexpr uintptr_t TargetGUID = 0x00;
    constexpr uintptr_t CastingSpellID = 0x00;
    constexpr uintptr_t ChannelingSpellID = 0x00;
}

namespace ObjectManager {
    constexpr uintptr_t FirstObject = 0x00000000; // TODO: Find this
    constexpr uintptr_t NextObject = 0x00;
    constexpr uintptr_t ObjectType = 0x14;
}

namespace Functions {
    // Function addresses for WoW client functions
    constexpr uintptr_t LuaCall = 0x00000000; // TODO: Find this
    constexpr uintptr_t GetObjectPtr = 0x00000000;
    constexpr uintptr_t EnumerateVisibleObjects = 0x00000000;
    constexpr uintptr_t CastSpellByID = 0x00000000;
    constexpr uintptr_t Intersect = 0x00000000; // Line of sight check
}

namespace Descriptors {
    // Object descriptor offsets
    constexpr uintptr_t GUID = 0x00;
    constexpr uintptr_t Type = 0x00;
    constexpr uintptr_t Entry = 0x00;
}

namespace Unit {
    constexpr uintptr_t Health = 0x00;
    constexpr uintptr_t MaxHealth = 0x00;
    constexpr uintptr_t Power = 0x00; // Mana/Rage/Energy
    constexpr uintptr_t MaxPower = 0x00;
    constexpr uintptr_t Level = 0x00;
    constexpr uintptr_t FactionTemplate = 0x00;
    constexpr uintptr_t Flags = 0x00;
    constexpr uintptr_t DynamicFlags = 0x00;
    constexpr uintptr_t BuffCount = 0x00;
    constexpr uintptr_t BuffBase = 0x00;
}

// How to find these offsets:
// 1. Use Cheat Engine to find your player's health/mana values
// 2. Use pointer scanning to find stable pointer paths
// 3. Use ReClass.NET to map out class structures
// 4. Use x64dbg or IDA Pro to reverse engineer functions
// 5. Compare with older WoW versions (structure patterns often similar)

} // namespace WoW::Offsets

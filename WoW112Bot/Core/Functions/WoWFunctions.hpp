#pragma once

#include "../Memory/MemoryManager.hpp"
#include "../Memory/Offsets.hpp"
#include <string>
#include <cstdint>

namespace WoW::Functions {

// This class wraps WoW client functions using assembly stubs
class WoWFunctions {
public:
    static WoWFunctions& Instance() {
        static WoWFunctions instance;
        return instance;
    }

    void Initialize() {
        // Initialize function pointers from offsets
        m_luaCallFunc = Offsets::Functions::LuaCall;
        m_castSpellFunc = Offsets::Functions::CastSpellByID;
    }

    // Execute Lua code in the WoW client
    // This requires assembly stub to call with correct calling convention
    void LuaCall(const std::string& luaCode) {
        if (m_luaCallFunc == 0) return;

        // Call assembly stub defined in WoWFunctions.asm
        // extern "C" void AsmLuaCall(const char* code, uintptr_t funcAddr);
        extern void AsmLuaCall(const char*, uintptr_t);
        AsmLuaCall(luaCode.c_str(), m_luaCallFunc);
    }

    // Cast a spell by ID
    void CastSpellByID(uint32_t spellId) {
        if (m_castSpellFunc == 0) return;

        // Call assembly stub
        extern void AsmCastSpell(uint32_t, uintptr_t);
        AsmCastSpell(spellId, m_castSpellFunc);
    }

    // Cast spell by name (uses Lua)
    void CastSpellByName(const std::string& spellName) {
        std::string lua = "CastSpellByName(\"" + spellName + "\")";
        LuaCall(lua);
    }

    // Target a unit by GUID
    void TargetUnit(uint64_t guid) {
        // This typically uses a client function or Lua
        // Example Lua approach:
        // LuaCall("/cleartarget");
        // Then call internal targeting function
    }

    // Send movement packet
    void MoveTo(float x, float y, float z) {
        // This requires calling ClickToMove or sending movement packets
        // Very version-specific implementation
    }

    // Interact with an object
    void Interact(uint64_t guid) {
        std::string lua = "InteractUnit(\"" + std::to_string(guid) + "\")";
        LuaCall(lua);
    }

    // Check line of sight
    bool LineOfSight(float x1, float y1, float z1, float x2, float y2, float z2) {
        // Call Intersect function from WoW client
        // Requires assembly stub
        return false; // TODO: Implement
    }

private:
    WoWFunctions() = default;

    uintptr_t m_luaCallFunc{0};
    uintptr_t m_castSpellFunc{0};
};

} // namespace WoW::Functions

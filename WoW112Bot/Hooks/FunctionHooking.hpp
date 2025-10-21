#pragma once

#include <Windows.h>
#include <cstdint>
#include <vector>
#include <memory>

namespace WoW::Hooks {

// Simple function hook using inline assembly jumps
class FunctionHook {
public:
    FunctionHook(uintptr_t targetFunc, uintptr_t hookFunc)
        : m_targetAddress(targetFunc)
        , m_hookAddress(hookFunc) {}

    ~FunctionHook() {
        if (m_installed) {
            Uninstall();
        }
    }

    bool Install() {
        if (m_installed) return true;
        if (m_targetAddress == 0 || m_hookAddress == 0) return false;

        // Save original bytes (14 bytes for x64 absolute jump)
        m_originalBytes.resize(14);
        memcpy(m_originalBytes.data(), reinterpret_cast<void*>(m_targetAddress), 14);

        // Change memory protection
        DWORD oldProtect;
        if (!VirtualProtect(reinterpret_cast<void*>(m_targetAddress), 14,
                           PAGE_EXECUTE_READWRITE, &oldProtect)) {
            return false;
        }

        // Write the hook jump
        // x64 absolute jump:
        // mov rax, address
        // jmp rax
        uint8_t* target = reinterpret_cast<uint8_t*>(m_targetAddress);

        // mov rax, hookAddress
        target[0] = 0x48;  // REX.W prefix
        target[1] = 0xB8;  // MOV RAX, imm64
        *reinterpret_cast<uint64_t*>(&target[2]) = m_hookAddress;

        // jmp rax
        target[10] = 0xFF; // JMP r/m64
        target[11] = 0xE0; // ModR/M byte for RAX

        // NOP the rest
        target[12] = 0x90;
        target[13] = 0x90;

        // Restore protection
        VirtualProtect(reinterpret_cast<void*>(m_targetAddress), 14, oldProtect, &oldProtect);

        m_installed = true;
        return true;
    }

    bool Uninstall() {
        if (!m_installed) return true;

        DWORD oldProtect;
        if (!VirtualProtect(reinterpret_cast<void*>(m_targetAddress), 14,
                           PAGE_EXECUTE_READWRITE, &oldProtect)) {
            return false;
        }

        // Restore original bytes
        memcpy(reinterpret_cast<void*>(m_targetAddress), m_originalBytes.data(), 14);

        VirtualProtect(reinterpret_cast<void*>(m_targetAddress), 14, oldProtect, &oldProtect);

        m_installed = false;
        return true;
    }

    [[nodiscard]] uintptr_t GetOriginalAddress() const {
        return m_targetAddress;
    }

    [[nodiscard]] const std::vector<uint8_t>& GetOriginalBytes() const {
        return m_originalBytes;
    }

private:
    uintptr_t m_targetAddress;
    uintptr_t m_hookAddress;
    std::vector<uint8_t> m_originalBytes;
    bool m_installed{false};
};

// For more complex hooking, integrate MinHook library
// https://github.com/TsudaKageyu/minhook
class HookManager {
public:
    static HookManager& Instance() {
        static HookManager instance;
        return instance;
    }

    void Initialize() {
        // Initialize MinHook if using it
        // MH_Initialize();
    }

    void Shutdown() {
        // Cleanup all hooks
        m_hooks.clear();
        // MH_Uninitialize();
    }

    std::shared_ptr<FunctionHook> CreateHook(uintptr_t target, uintptr_t hook) {
        auto hookObj = std::make_shared<FunctionHook>(target, hook);
        if (hookObj->Install()) {
            m_hooks.push_back(hookObj);
            return hookObj;
        }
        return nullptr;
    }

private:
    HookManager() = default;
    std::vector<std::shared_ptr<FunctionHook>> m_hooks;
};

// Assembly function declarations
extern "C" {
    void AsmLuaCall(const char* code, uintptr_t funcAddr);
    void AsmCastSpell(uint32_t spellId, uintptr_t funcAddr);

    uint64_t AsmReadMemory64(uintptr_t address);
    uint32_t AsmReadMemory32(uintptr_t address);
    uint16_t AsmReadMemory16(uintptr_t address);
    uint8_t AsmReadMemory8(uintptr_t address);

    void AsmWriteMemory64(uintptr_t address, uint64_t value);
    void AsmWriteMemory32(uintptr_t address, uint32_t value);

    uintptr_t AsmGetRIP();

    extern uint64_t g_OriginalEnumerate;
}

} // namespace WoW::Hooks

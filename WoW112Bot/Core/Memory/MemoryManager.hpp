#pragma once

#include <Windows.h>
#include <concepts>
#include <optional>
#include <span>
#include <string>
#include <cstdint>
#include <type_traits>

namespace WoW::Memory {

// Concept for types that can be safely read from memory
template<typename T>
concept TriviallyCopyable = std::is_trivially_copyable_v<T>;

// Concept for pointer types
template<typename T>
concept PointerType = std::is_pointer_v<T>;

class MemoryManager {
public:
    static MemoryManager& Instance() {
        static MemoryManager instance;
        return instance;
    }

    // Initialize with current process handle
    void Initialize() {
        m_processHandle = GetCurrentProcess();
        m_baseAddress = reinterpret_cast<uintptr_t>(GetModuleHandleA(nullptr));
    }

    // Read a trivially copyable type from memory
    template<TriviallyCopyable T>
    [[nodiscard]] std::optional<T> Read(uintptr_t address) const noexcept {
        if (address == 0) return std::nullopt;

        __try {
            return *reinterpret_cast<T*>(address);
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            // Log access violation
            return std::nullopt;
        }
    }

    // Read a pointer and dereference it
    template<typename T>
    [[nodiscard]] std::optional<T> ReadPointer(uintptr_t address) const noexcept {
        auto ptr = Read<uintptr_t>(address);
        if (!ptr || *ptr == 0) return std::nullopt;
        return Read<T>(*ptr);
    }

    // Follow a pointer chain
    template<typename T>
    [[nodiscard]] std::optional<T> ReadPointerChain(uintptr_t base, std::span<const uint32_t> offsets) const noexcept {
        uintptr_t current = base;

        for (size_t i = 0; i < offsets.size() - 1; ++i) {
            auto next = Read<uintptr_t>(current + offsets[i]);
            if (!next || *next == 0) return std::nullopt;
            current = *next;
        }

        return Read<T>(current + offsets.back());
    }

    // Read a null-terminated string
    [[nodiscard]] std::string ReadString(uintptr_t address, size_t maxLength = 256) const noexcept {
        if (address == 0) return "";

        std::string result;
        result.reserve(maxLength);

        __try {
            const char* str = reinterpret_cast<const char*>(address);
            size_t len = strnlen_s(str, maxLength);
            result.assign(str, len);
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            return "";
        }

        return result;
    }

    // Write to memory
    template<TriviallyCopyable T>
    bool Write(uintptr_t address, const T& value) noexcept {
        if (address == 0) return false;

        DWORD oldProtect;
        if (!VirtualProtect(reinterpret_cast<void*>(address), sizeof(T),
                           PAGE_EXECUTE_READWRITE, &oldProtect)) {
            return false;
        }

        __try {
            *reinterpret_cast<T*>(address) = value;
            VirtualProtect(reinterpret_cast<void*>(address), sizeof(T), oldProtect, &oldProtect);
            return true;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            VirtualProtect(reinterpret_cast<void*>(address), sizeof(T), oldProtect, &oldProtect);
            return false;
        }
    }

    // Get module base address
    [[nodiscard]] uintptr_t GetBaseAddress() const noexcept {
        return m_baseAddress;
    }

    // Call assembly stub for executing code
    // This would interface with your .asm files
    template<typename ReturnType, typename... Args>
    ReturnType ExecuteAsm(void* asmFunc, Args... args) {
        using FuncPtr = ReturnType(*)(Args...);
        auto func = reinterpret_cast<FuncPtr>(asmFunc);
        return func(args...);
    }

private:
    MemoryManager() = default;
    ~MemoryManager() = default;
    MemoryManager(const MemoryManager&) = delete;
    MemoryManager& operator=(const MemoryManager&) = delete;

    HANDLE m_processHandle{nullptr};
    uintptr_t m_baseAddress{0};
};

} // namespace WoW::Memory

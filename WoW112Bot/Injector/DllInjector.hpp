#pragma once

#include <Windows.h>
#include <string>
#include <iostream>
#include <filesystem>

namespace WoW::Injector {

class DllInjector {
public:
    // Inject DLL into a running process
    static bool InjectDLL(DWORD processId, const std::string& dllPath) {
        // Verify DLL exists
        if (!std::filesystem::exists(dllPath)) {
            std::cerr << "DLL not found: " << dllPath << std::endl;
            return false;
        }

        // Open the target process
        HANDLE hProcess = OpenProcess(
            PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION |
            PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ,
            FALSE, processId);

        if (!hProcess) {
            std::cerr << "Failed to open process. Error: " << GetLastError() << std::endl;
            return false;
        }

        // Allocate memory in target process for DLL path
        size_t dllPathSize = dllPath.length() + 1;
        void* allocMem = VirtualAllocEx(hProcess, nullptr, dllPathSize,
                                       MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);

        if (!allocMem) {
            std::cerr << "Failed to allocate memory. Error: " << GetLastError() << std::endl;
            CloseHandle(hProcess);
            return false;
        }

        // Write DLL path to target process
        if (!WriteProcessMemory(hProcess, allocMem, dllPath.c_str(),
                               dllPathSize, nullptr)) {
            std::cerr << "Failed to write memory. Error: " << GetLastError() << std::endl;
            VirtualFreeEx(hProcess, allocMem, 0, MEM_RELEASE);
            CloseHandle(hProcess);
            return false;
        }

        // Get address of LoadLibraryA
        HMODULE hKernel32 = GetModuleHandleA("kernel32.dll");
        if (!hKernel32) {
            std::cerr << "Failed to get kernel32.dll handle." << std::endl;
            VirtualFreeEx(hProcess, allocMem, 0, MEM_RELEASE);
            CloseHandle(hProcess);
            return false;
        }

        void* loadLibraryAddr = GetProcAddress(hKernel32, "LoadLibraryA");
        if (!loadLibraryAddr) {
            std::cerr << "Failed to get LoadLibraryA address." << std::endl;
            VirtualFreeEx(hProcess, allocMem, 0, MEM_RELEASE);
            CloseHandle(hProcess);
            return false;
        }

        // Create remote thread to load the DLL
        HANDLE hThread = CreateRemoteThread(hProcess, nullptr, 0,
            reinterpret_cast<LPTHREAD_START_ROUTINE>(loadLibraryAddr),
            allocMem, 0, nullptr);

        if (!hThread) {
            std::cerr << "Failed to create remote thread. Error: " << GetLastError() << std::endl;
            VirtualFreeEx(hProcess, allocMem, 0, MEM_RELEASE);
            CloseHandle(hProcess);
            return false;
        }

        // Wait for thread to complete
        WaitForSingleObject(hThread, INFINITE);

        // Cleanup
        CloseHandle(hThread);
        VirtualFreeEx(hProcess, allocMem, 0, MEM_RELEASE);
        CloseHandle(hProcess);

        std::cout << "Successfully injected DLL into process " << processId << std::endl;
        return true;
    }

    // Find WoW process by name
    static DWORD FindProcessByName(const std::string& processName) {
        HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hSnapshot == INVALID_HANDLE_VALUE) {
            return 0;
        }

        PROCESSENTRY32 pe32;
        pe32.dwSize = sizeof(PROCESSENTRY32);

        if (!Process32First(hSnapshot, &pe32)) {
            CloseHandle(hSnapshot);
            return 0;
        }

        do {
            if (_stricmp(pe32.szExeFile, processName.c_str()) == 0) {
                CloseHandle(hSnapshot);
                return pe32.th32ProcessID;
            }
        } while (Process32Next(hSnapshot, &pe32));

        CloseHandle(hSnapshot);
        return 0;
    }

private:
    DllInjector() = default;
};

} // namespace WoW::Injector

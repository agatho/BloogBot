// Injector executable
// This program injects the bot DLL into the WoW process

#include "DllInjector.hpp"
#include <iostream>
#include <filesystem>
#include <conio.h>

int main(int argc, char* argv[]) {
    std::cout << "=================================================\n";
    std::cout << "   WoW 11.2 Bot Injector\n";
    std::cout << "   Educational Use Only - For Private Servers\n";
    std::cout << "=================================================\n\n";

    // Get the DLL path (should be in same directory as injector)
    std::filesystem::path exePath = std::filesystem::current_path();
    std::filesystem::path dllPath = exePath / "WoW112Bot.dll";

    if (!std::filesystem::exists(dllPath)) {
        std::cerr << "Error: WoW112Bot.dll not found in current directory!\n";
        std::cerr << "Expected: " << dllPath << "\n\n";
        std::cout << "Press any key to exit...";
        _getch();
        return 1;
    }

    std::cout << "[*] DLL found: " << dllPath << "\n\n";

    // Look for WoW process
    std::cout << "[*] Searching for WoW process...\n";

    // Common WoW executable names - adjust for your server
    const char* wowExeNames[] = {
        "Wow.exe",
        "WowClassic.exe",
        "WowB.exe",
        "WoW-64.exe",
        nullptr
    };

    DWORD processId = 0;
    const char* foundExe = nullptr;

    for (int i = 0; wowExeNames[i] != nullptr; ++i) {
        processId = WoW::Injector::DllInjector::FindProcessByName(wowExeNames[i]);
        if (processId != 0) {
            foundExe = wowExeNames[i];
            break;
        }
    }

    if (processId == 0) {
        std::cerr << "Error: Could not find WoW process!\n";
        std::cerr << "Searched for:\n";
        for (int i = 0; wowExeNames[i] != nullptr; ++i) {
            std::cerr << "  - " << wowExeNames[i] << "\n";
        }
        std::cerr << "\nPlease ensure WoW is running.\n\n";
        std::cout << "Press any key to exit...";
        _getch();
        return 1;
    }

    std::cout << "[*] Found WoW process: " << foundExe << " (PID: " << processId << ")\n";
    std::cout << "[*] Injecting DLL...\n\n";

    // Inject the DLL
    if (WoW::Injector::DllInjector::InjectDLL(processId, dllPath.string())) {
        std::cout << "\n[SUCCESS] Bot DLL injected successfully!\n";
        std::cout << "\nThe bot should now be running in the WoW process.\n";
        std::cout << "Look for a console window in the WoW client.\n\n";
    } else {
        std::cerr << "\n[ERROR] Failed to inject DLL!\n";
        std::cerr << "Possible reasons:\n";
        std::cerr << "  - Insufficient permissions (try running as Administrator)\n";
        std::cerr << "  - Anti-virus blocking injection\n";
        std::cerr << "  - WoW process protected by anti-cheat\n\n";
    }

    std::cout << "Press any key to exit...";
    _getch();
    return 0;
}

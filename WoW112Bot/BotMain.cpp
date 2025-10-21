// Main DLL entry point for the bot

#include <Windows.h>
#include <thread>
#include <iostream>

#include "Core/Memory/MemoryManager.hpp"
#include "Core/Objects/ObjectManager.hpp"
#include "Core/Functions/WoWFunctions.hpp"
#include "Core/Navigation/PathFinder.hpp"
#include "AI/Profiles/FrostMageBot.hpp"
#include "Hooks/FunctionHooking.hpp"

namespace WoW {

class BotApplication {
public:
    static BotApplication& Instance() {
        static BotApplication instance;
        return instance;
    }

    void Initialize() {
        // Create console for debugging
        AllocConsole();
        FILE* fDummy;
        freopen_s(&fDummy, "CONOUT$", "w", stdout);
        freopen_s(&fDummy, "CONOUT$", "w", stderr);

        std::cout << "=================================================\n";
        std::cout << "   WoW 11.2 Bot - C++20 Implementation\n";
        std::cout << "   Educational Use Only\n";
        std::cout << "=================================================\n\n";

        // Initialize core systems
        std::cout << "[*] Initializing memory manager..." << std::endl;
        Memory::MemoryManager::Instance().Initialize();

        std::cout << "[*] Initializing hook manager..." << std::endl;
        Hooks::HookManager::Instance().Initialize();

        std::cout << "[*] Initializing WoW functions..." << std::endl;
        Functions::WoWFunctions::Instance().Initialize();

        std::cout << "[*] Initializing object manager..." << std::endl;
        Objects::ObjectManager::Instance().Initialize();

        std::cout << "[*] Initializing pathfinder..." << std::endl;
        // Get DLL directory for mmaps
        char dllPath[MAX_PATH];
        GetModuleFileNameA(nullptr, dllPath, MAX_PATH);
        std::string mmapPath = std::string(dllPath);
        mmapPath = mmapPath.substr(0, mmapPath.find_last_of("\\/")) + "\\mmaps\\";
        Navigation::PathFinder::Instance().Initialize(mmapPath);

        std::cout << "\n[*] All systems initialized successfully!\n\n";
        std::cout << "Commands:\n";
        std::cout << "  start  - Start the bot\n";
        std::cout << "  stop   - Stop the bot\n";
        std::cout << "  status - Show bot status\n";
        std::cout << "  quit   - Unload the bot\n\n";

        m_initialized = true;
    }

    void Run() {
        if (!m_initialized) {
            Initialize();
        }

        // Create bot instance
        m_bot = std::make_unique<AI::Profiles::FrostMageBot>();
        m_bot->Initialize();

        // Main update loop
        while (m_running) {
            ProcessCommands();

            if (m_bot && m_bot->IsRunning()) {
                m_bot->Update();
            }

            // Update at ~30 FPS
            std::this_thread::sleep_for(std::chrono::milliseconds(33));
        }

        Cleanup();
    }

    void Stop() {
        m_running = false;
    }

private:
    BotApplication() = default;

    void ProcessCommands() {
        // Check for user input (non-blocking)
        if (_kbhit()) {
            std::string command;
            std::getline(std::cin, command);

            if (command == "start") {
                std::cout << "[*] Starting bot..." << std::endl;
                m_bot->Start();
            }
            else if (command == "stop") {
                std::cout << "[*] Stopping bot..." << std::endl;
                m_bot->Stop();
            }
            else if (command == "status") {
                ShowStatus();
            }
            else if (command == "quit") {
                std::cout << "[*] Shutting down..." << std::endl;
                if (m_bot) m_bot->Stop();
                Stop();
            }
            else {
                std::cout << "Unknown command: " << command << std::endl;
            }
        }
    }

    void ShowStatus() {
        std::cout << "\n=== Bot Status ===\n";
        std::cout << "Running: " << (m_bot && m_bot->IsRunning() ? "Yes" : "No") << "\n";

        auto player = Objects::ObjectManager::Instance().GetPlayer();
        if (player) {
            auto pos = player->GetPosition();
            std::cout << "Player Position: (" << pos.x << ", " << pos.y << ", " << pos.z << ")\n";
            std::cout << "Health: " << player->GetHealthPercent() << "%\n";
            std::cout << "Mana: " << player->GetManaPercent() << "%\n";
            std::cout << "Level: " << player->GetLevel() << "\n";
        } else {
            std::cout << "Player: Not found\n";
        }

        auto units = Objects::ObjectManager::Instance().GetUnits();
        std::cout << "Visible Units: " << units.size() << "\n";

        std::cout << "==================\n\n";
    }

    void Cleanup() {
        std::cout << "[*] Cleaning up..." << std::endl;

        if (m_bot) {
            m_bot->Stop();
            m_bot.reset();
        }

        Navigation::PathFinder::Instance().Cleanup();
        Hooks::HookManager::Instance().Shutdown();

        std::cout << "[*] Cleanup complete. Goodbye!" << std::endl;
        FreeConsole();
    }

    bool m_initialized{false};
    bool m_running{true};
    std::unique_ptr<AI::Profiles::FrostMageBot> m_bot;
};

} // namespace WoW

// Thread that runs the bot
DWORD WINAPI BotThread(LPVOID lpParam) {
    WoW::BotApplication::Instance().Run();
    return 0;
}

// DLL entry point
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
        case DLL_PROCESS_ATTACH:
            // Disable thread library calls for performance
            DisableThreadLibraryCalls(hModule);

            // Create a thread to run the bot
            CreateThread(nullptr, 0, BotThread, nullptr, 0, nullptr);
            break;

        case DLL_PROCESS_DETACH:
            WoW::BotApplication::Instance().Stop();
            break;
    }

    return TRUE;
}

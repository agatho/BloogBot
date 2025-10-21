# WoW 11.2 Bot - Complete Usage Guide

## Quick Start

### 1. Prerequisites

- ✅ Windows 10/11 (64-bit)
- ✅ Visual Studio 2022 with C++ workload
- ✅ WoW 11.2 private server client
- ✅ Administrator privileges

### 2. Build the Bot

See `BUILD_INSTRUCTIONS.md` for detailed build steps.

Quick version:
```cmd
cd WoW112Bot
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022" -A x64
cmake --build . --config Release
```

### 3. Find Memory Offsets

See `OFFSET_FINDING_GUIDE.md` for detailed instructions.

You MUST update `Core/Memory/Offsets.hpp` with correct values for your server!

### 4. Inject and Run

1. **Start your WoW client**
2. **Run BotInjector.exe as Administrator**
3. **Look for console window in WoW**
4. **Type commands** (start, stop, status, quit)

## Architecture Overview

```
┌─────────────────────────────────────────────────────────────────┐
│                        WoW Client Process                        │
├─────────────────────────────────────────────────────────────────┤
│                                                                  │
│  ┌───────────────────────────────────────────────────────────┐  │
│  │                    WoW112Bot.dll                          │  │
│  │                                                            │  │
│  │  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐   │  │
│  │  │    Memory    │  │   Objects    │  │  Functions   │   │  │
│  │  │   Manager    │→ │   Manager    │→ │   Wrapper    │   │  │
│  │  └──────────────┘  └──────────────┘  └──────────────┘   │  │
│  │         ↓                  ↓                  ↓          │  │
│  │  ┌──────────────────────────────────────────────────┐   │  │
│  │  │         AI State Machine                          │   │  │
│  │  │  ┌────────┐ → ┌────────┐ → ┌────────┐           │   │  │
│  │  │  │ Idle   │   │ Move   │   │ Combat │           │   │  │
│  │  │  └────────┘   └────────┘   └────────┘           │   │  │
│  │  └──────────────────────────────────────────────────┘   │  │
│  │         ↓                                                │  │
│  │  ┌──────────────────────────────────────────────────┐   │  │
│  │  │         Bot Profile (e.g., FrostMageBot)          │   │  │
│  │  │  - Class-specific combat rotation                 │   │  │
│  │  │  - Spell priorities and cooldowns                 │   │  │
│  │  │  - Movement and positioning logic                 │   │  │
│  │  └──────────────────────────────────────────────────┘   │  │
│  │                                                            │  │
│  └───────────────────────────────────────────────────────────┘  │
│                          ↕ (Assembly Hooks)                     │
│  ┌───────────────────────────────────────────────────────────┐  │
│  │              WoW Client Native Code                        │  │
│  │  - LuaCall()                                               │  │
│  │  - CastSpell()                                             │  │
│  │  - EnumerateObjects()                                      │  │
│  │  - Movement functions                                      │  │
│  └───────────────────────────────────────────────────────────┘  │
│                                                                  │
└─────────────────────────────────────────────────────────────────┘
```

## Creating Your Own Bot Profile

### Step 1: Create Bot Class

Create a new file: `AI/Profiles/YourClassBot.hpp`

```cpp
#pragma once

#include "../States/CombatState.hpp"

namespace WoW::AI::Profiles {

// Define your spells
namespace YourClassSpells {
    constexpr uint32_t Spell1 = 12345;
    constexpr uint32_t Spell2 = 67890;
    // ... etc
}

// Create combat state
class YourClassCombat : public States::CombatState {
public:
    explicit YourClassCombat(std::shared_ptr<Objects::WoWUnit> target)
        : CombatState(std::move(target)) {}

protected:
    void ExecuteCombatRotation(Objects::LocalPlayer& player,
                              Objects::WoWUnit& target) override {
        auto& functions = Functions::WoWFunctions::Instance();

        // Your combat logic here
        if (player.GetHealthPercent() < 30.0f) {
            // Use defensive cooldown
            functions.CastSpellByID(YourClassSpells::DefensiveSpell);
            return;
        }

        if (target.GetHealthPercent() > 80.0f) {
            // Use offensive cooldown
            functions.CastSpellByID(YourClassSpells::Cooldown);
        }

        // Regular rotation
        if (!IsSpellOnCooldown(YourClassSpells::Spell1)) {
            functions.CastSpellByID(YourClassSpells::Spell1);
        } else {
            functions.CastSpellByID(YourClassSpells::Spell2);
        }
    }

private:
    bool IsSpellOnCooldown(uint32_t spellId) {
        // Implement cooldown tracking
        return false;
    }
};

} // namespace WoW::AI::Profiles
```

### Step 2: Integrate into BotMain.cpp

```cpp
#include "AI/Profiles/YourClassBot.hpp"

// In BotApplication::Run()
m_bot = std::make_unique<AI::Profiles::YourClassBot>();
```

### Step 3: Rebuild

```cmd
cmake --build build --config Release
```

## Advanced Features

### Custom States

Create new states by inheriting from `BotState`:

```cpp
// AI/States/MyCustomState.hpp
#pragma once
#include "../BotState.hpp"

namespace WoW::AI::States {

class MyCustomState : public BotState {
public:
    void Update() override {
        // Your logic here

        // Transition to another state
        if (condition) {
            PushState(std::make_unique<OtherState>());
        }

        // Exit this state
        if (shouldExit) {
            PopState();
        }
    }

    std::string_view GetName() const override {
        return "MyCustomState";
    }
};

} // namespace WoW::AI::States
```

### Adding Navigation

1. **Copy Navigation folder from BloogBot**
   ```
   BloogBot/Navigation/ → WoW112Bot/Navigation/
   ```

2. **Update CMakeLists.txt**
   ```cmake
   add_subdirectory(Navigation)
   target_link_libraries(WoW112Bot PRIVATE Navigation)
   ```

3. **Get movement maps (mmaps)**
   - Extract from your server's data
   - Place in `mmaps/` folder next to WoW112Bot.dll

4. **Use PathFinder**
   ```cpp
   auto& pathfinder = Navigation::PathFinder::Instance();
   auto result = pathfinder.FindPath(startPos, endPos, mapId);

   if (result.success) {
       for (const auto& waypoint : result.waypoints) {
           // Move to waypoint
       }
   }
   ```

### Function Hooking

To intercept WoW functions:

```cpp
#include "Hooks/FunctionHooking.hpp"

// Define your hook function
void MyHookFunction() {
    // Your code here

    // Call original function
    // originalFunction();
}

// Install hook
auto& hookMgr = Hooks::HookManager::Instance();
auto hook = hookMgr.CreateHook(
    Offsets::Functions::TargetFunction,
    reinterpret_cast<uintptr_t>(&MyHookFunction)
);
```

### Reading Complex Structures

For nested structures:

```cpp
// Example: Reading buff array
auto buffBase = memory.Read<uintptr_t>(unitAddr + 0x100);
if (buffBase) {
    for (int i = 0; i < 40; ++i) {  // Max 40 buffs
        auto spellId = memory.Read<uint32_t>(*buffBase + i * 0x10);
        auto duration = memory.Read<uint32_t>(*buffBase + i * 0x10 + 0x4);

        if (spellId && *spellId != 0) {
            // Process buff
        }
    }
}
```

## Debugging

### Enable Debug Console

Already enabled in BotMain.cpp via `AllocConsole()`.

### Logging

Add logging to your code:

```cpp
std::cout << "[DEBUG] Player health: " << player.GetHealth() << std::endl;
```

### Visual Studio Debugging

1. **Attach to WoW process**
   ```
   Debug → Attach to Process → Select Wow.exe
   ```

2. **Set breakpoints** in your C++ code

3. **Inject DLL** via BotInjector.exe

4. **Debug as normal**

### Common Issues

#### Bot doesn't start
- Check if WoW process is running
- Verify injection was successful (look for console)
- Check offsets are correct

#### Crashes on startup
- Wrong offsets (most common)
- Memory access violations
- Incompatible WoW version

#### Bot doesn't cast spells
- Spell IDs might be wrong
- Check if LuaCall function address is correct
- Verify function calling convention in assembly

#### Movement doesn't work
- Movement functions are very version-specific
- May need to hook ClickToMove or packet sending
- Check if using correct movement function address

## Performance Tuning

### Update Frequency

Adjust in BotMain.cpp:

```cpp
// Default: ~30 FPS (33ms)
std::this_thread::sleep_for(std::chrono::milliseconds(33));

// For faster updates: ~60 FPS (16ms)
std::this_thread::sleep_for(std::chrono::milliseconds(16));

// For lower CPU usage: ~15 FPS (66ms)
std::this_thread::sleep_for(std::chrono::milliseconds(66));
```

### Object Manager Refresh Rate

In ObjectManager.hpp:

```cpp
if (elapsed > 1000) {  // Default: 1 second
    objMgr.RefreshObjects();
}

// For more responsive: 500ms
if (elapsed > 500) {
    objMgr.RefreshObjects();
}
```

### Compiler Optimizations

Use Release build for best performance:
```cmd
cmake --build build --config Release
```

Additional flags in CMakeLists.txt:
```cmake
if(MSVC)
    add_compile_options(/O2 /GL)  # Maximum optimization
    add_link_options(/LTCG)       # Link-time code generation
endif()
```

## Safety Features

### Killswitch

Add to BotMain.cpp:

```cpp
void Update() {
    // Stop bot if certain conditions met
    auto player = ObjectManager::Instance().GetPlayer();
    if (!player) {
        Stop();
        return;
    }

    // Stop if player dies
    if (player->IsDead()) {
        Stop();
        std::cout << "Bot stopped: Player died" << std::endl;
        return;
    }

    // Stop if enemy player nearby (anti-PvP)
    auto players = ObjectManager::Instance().GetPlayers();
    for (const auto& p : players) {
        if (p->IsHostile() && p->DistanceTo(*player) < 50.0f) {
            Stop();
            std::cout << "Bot stopped: Enemy player detected" << std::endl;
            return;
        }
    }
}
```

### Randomization

Add human-like delays:

```cpp
#include <random>

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> dis(800, 1200);

// Add random delay to spell casts
std::this_thread::sleep_for(std::chrono::milliseconds(dis(gen)));
```

## Best Practices

### 1. Always Validate Pointers

```cpp
// BAD
auto health = memory.Read<uint32_t>(playerAddr + 0x20);
DoSomething(*health);  // CRASH if health is nullopt

// GOOD
auto health = memory.Read<uint32_t>(playerAddr + 0x20);
if (health && *health > 0) {
    DoSomething(*health);
}
```

### 2. Use RAII for Hooks

```cpp
class ScopedHook {
public:
    ScopedHook(uintptr_t target, uintptr_t hook) {
        m_hook = HookManager::Instance().CreateHook(target, hook);
    }

    ~ScopedHook() {
        if (m_hook) {
            m_hook->Uninstall();
        }
    }

private:
    std::shared_ptr<FunctionHook> m_hook;
};
```

### 3. Exception Safety

```cpp
try {
    // Bot logic
    m_stateMachine->Update();
} catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    // Recover gracefully
}
```

### 4. Thread Safety

If using multiple threads:

```cpp
#include <mutex>

std::mutex g_objectMutex;

void UpdateObjects() {
    std::lock_guard<std::mutex> lock(g_objectMutex);
    // Update objects safely
}
```

## Community & Resources

### Learning Resources

- **C++20 Features**: https://en.cppreference.com/w/cpp/20
- **x64 Assembly**: https://www.intel.com/content/www/us/en/developer/articles/technical/intel-sdm.html
- **Reverse Engineering**: https://beginners.re/

### WoW Bot Communities

- OwnedCore (Forums)
- UnknownCheats (Memory hacking)
- ElvUI / WeakAuras (Lua reference)

### Contributing

If you improve this framework:
1. Document your changes
2. Share with the community
3. Teach others!

## Legal Disclaimer

**This software is for educational purposes only.**

- Only use on private servers with permission
- Never use on retail WoW (violates Blizzard ToS)
- Respect server rules and community
- Be responsible and ethical

---

**Happy botting! Remember: This is a learning tool. Teach your kids about:**
- Reverse engineering
- Memory management
- Software architecture
- x64 assembly
- Game AI programming

**These are valuable skills for their future in computer science!**

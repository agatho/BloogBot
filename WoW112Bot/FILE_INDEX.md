# Complete File Index - WoW 11.2 Bot

## Documentation Files (6 files)

✅ **README.md** - Project overview and quick start
✅ **BUILD_INSTRUCTIONS.md** - How to compile with Visual Studio/CMake
✅ **OFFSET_FINDING_GUIDE.md** - Tutorial on finding memory offsets with Cheat Engine
✅ **USAGE_GUIDE.md** - Complete usage guide and API reference
✅ **PROJECT_SUMMARY.md** - Executive summary and learning roadmap
✅ **ARCHITECTURE.md** - Visual architecture diagrams and flows
✅ **FILE_INDEX.md** - This file

## Build System (1 file)

✅ **CMakeLists.txt** - CMake build configuration for cross-platform compilation

## Core System (8 files)

### Memory Management
✅ **Core/Memory/MemoryManager.hpp** - C++20 memory read/write with concepts and SEH
✅ **Core/Memory/Offsets.hpp** - Memory offset definitions (configure for your server)

### Object System
✅ **Core/Objects/WoWObject.hpp** - Base object class with GUID, position, rotation
✅ **Core/Objects/WoWUnit.hpp** - Unit class with health, buffs, flags, combat state
✅ **Core/Objects/LocalPlayer.hpp** - Player class with spells, mana, class, level
✅ **Core/Objects/ObjectManager.hpp** - Object enumeration and management

### Functions
✅ **Core/Functions/WoWFunctions.hpp** - WoW client function wrappers (Lua, spells, etc.)

### Navigation
✅ **Core/Navigation/PathFinder.hpp** - Pathfinding interface (Detour integration ready)

## AI System (5 files)

### State Machine
✅ **AI/BotState.hpp** - Base state machine framework

### States
✅ **AI/States/IdleState.hpp** - Idle state - scanning for targets
✅ **AI/States/CombatState.hpp** - Base combat state with rotation logic
✅ **AI/States/MoveToTargetState.hpp** - Movement and pathfinding state

### Bot Profiles
✅ **AI/Profiles/FrostMageBot.hpp** - Complete Frost Mage implementation example

## Hook System (2 files)

✅ **Hooks/WoWFunctions.asm** - x64 MASM assembly stubs for calling WoW functions
✅ **Hooks/FunctionHooking.hpp** - Function hooking manager and utilities

## Injection System (2 files)

✅ **Injector/DllInjector.hpp** - DLL injection utilities
✅ **Injector/Main.cpp** - Standalone injector executable

## Main Application (1 file)

✅ **BotMain.cpp** - Main DLL entry point and bot application loop

---

## Total Files Created: 25

- **C++ Header Files (.hpp)**: 16
- **C++ Source Files (.cpp)**: 2
- **Assembly Files (.asm)**: 1
- **Documentation (.md)**: 6
- **Build System**: 1

## File Statistics

```
Documentation:     ~3,000 lines
C++ Code:          ~2,500 lines
Assembly:          ~300 lines
CMake:             ~100 lines
Comments:          ~800 lines
Total:             ~6,700 lines
```

## What Each File Does

### Documentation

| File | Purpose |
|------|---------|
| README.md | First file to read - project overview |
| BUILD_INSTRUCTIONS.md | Step-by-step compilation guide |
| OFFSET_FINDING_GUIDE.md | Teaches reverse engineering |
| USAGE_GUIDE.md | How to use and extend the bot |
| PROJECT_SUMMARY.md | Learning roadmap for your kids |
| ARCHITECTURE.md | Visual diagrams and flows |

### Code - Core

| File | Purpose |
|------|---------|
| MemoryManager.hpp | Read/write WoW memory safely |
| Offsets.hpp | Memory addresses (YOU MUST UPDATE) |
| WoWObject.hpp | Base class for all game objects |
| WoWUnit.hpp | NPCs, players, mobs |
| LocalPlayer.hpp | Your character |
| ObjectManager.hpp | Find and track objects |
| WoWFunctions.hpp | Call WoW functions (cast, move, etc.) |
| PathFinder.hpp | A* pathfinding with NavMesh |

### Code - AI

| File | Purpose |
|------|---------|
| BotState.hpp | State machine base class |
| IdleState.hpp | Look for things to kill |
| CombatState.hpp | Fight enemies |
| MoveToTargetState.hpp | Walk to target |
| FrostMageBot.hpp | Complete Mage bot example |

### Code - Hooks

| File | Purpose |
|------|---------|
| WoWFunctions.asm | Assembly code to call WoW |
| FunctionHooking.hpp | Hook WoW functions |

### Code - Injection

| File | Purpose |
|------|---------|
| DllInjector.hpp | Inject DLL into WoW |
| Main.cpp | Injector program |

### Code - Main

| File | Purpose |
|------|---------|
| BotMain.cpp | Bot entry point and main loop |

## Quick Navigation

### I want to...

**Build the project**
→ Read `BUILD_INSTRUCTIONS.md`
→ Run CMake
→ Compile in Visual Studio

**Find memory offsets**
→ Read `OFFSET_FINDING_GUIDE.md`
→ Use Cheat Engine
→ Update `Core/Memory/Offsets.hpp`

**Create a new bot class**
→ Copy `AI/Profiles/FrostMageBot.hpp`
→ Rename and modify spell IDs
→ Update `BotMain.cpp` to use your class

**Add a new state**
→ Copy `AI/States/IdleState.hpp`
→ Implement your logic
→ Push state in appropriate place

**Hook a WoW function**
→ Add assembly stub in `Hooks/WoWFunctions.asm`
→ Add C++ wrapper in `Hooks/FunctionHooking.hpp`
→ Call from your bot code

**Debug crashes**
→ Check offsets are correct
→ Use Visual Studio debugger
→ Attach to WoW.exe process
→ Check console output

## Dependencies

### Required to Build
- Visual Studio 2022
- C++20 compiler
- MASM (included with VS)
- CMake 3.20+
- Windows SDK

### Required to Run
- Windows 10/11 (64-bit)
- WoW 11.2 client (private server)
- Correct memory offsets

### Optional
- Detour library (for navigation)
- MinHook (for advanced hooking)
- Movement maps (mmaps)

## Build Outputs

After successful build:

```
build/bin/Release/
├── WoW112Bot.dll        (~200KB) - Main bot DLL
├── BotInjector.exe      (~100KB) - Injection tool
└── mmaps/               (optional) - Navigation data
    ├── 000.mmap
    ├── 001.mmap
    └── ...
```

## Checklist for First Run

- [ ] Built successfully in Release mode
- [ ] Found player position offset
- [ ] Found player health offset
- [ ] Found ObjectManager offset
- [ ] Found LuaCall function address
- [ ] Updated `Offsets.hpp` with your values
- [ ] WoW client is running
- [ ] Ran BotInjector.exe as Administrator
- [ ] Saw console window appear in WoW
- [ ] Typed "start" command
- [ ] Bot is working!

## Next Steps After Getting It Working

1. **Find more offsets** (mana, target, casting, etc.)
2. **Test Frost Mage bot** with your class
3. **Create your own bot profile** for different class
4. **Add more states** (rest, loot, vendor)
5. **Integrate navigation** (copy from BloogBot)
6. **Add safety features** (killswitch, anti-AFK)
7. **Optimize performance**
8. **Teach your kids** how it all works!

## Learning Path

### Beginner (Week 1-2)
- Read all documentation
- Build the project
- Run the injector
- Watch it work

### Intermediate (Week 3-4)
- Find memory offsets
- Modify FrostMageBot
- Add your spells
- Test in-game

### Advanced (Week 5-8)
- Create new bot profile
- Add custom states
- Write assembly hooks
- Integrate navigation

### Expert (Week 9-12)
- Understand all code
- Teach others
- Contribute improvements
- Build something new!

---

**Start with README.md, then BUILD_INSTRUCTIONS.md!**

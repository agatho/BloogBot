# WoW 11.2 Bot - Pure C++20 Implementation

Educational bot framework for WoW 11.2 private servers, written in pure C++20 and x64 assembly.

## Architecture Overview

Based on BloogBot's proven architecture, rewritten in modern C++:

```
Injector (C++20)
    ↓
Bot.dll (C++20 + ASM)
    ├── Memory System (C++20 + inline ASM)
    ├── Object Manager (C++20 with concepts)
    ├── AI State Machine (C++20 with coroutines)
    ├── Navigation (Detour library)
    └── Bot Profiles (Class-specific logic)
```

## Project Structure

```
WoW112Bot/
├── Injector/           # DLL injection tool
├── Core/               # Core bot systems
│   ├── Memory/         # Memory management
│   ├── Objects/        # Game object abstractions
│   ├── Functions/      # WoW function wrappers
│   └── Navigation/     # Pathfinding
├── AI/                 # State machine and bot profiles
│   ├── States/         # Shared bot states
│   └── Profiles/       # Class-specific bots
├── Hooks/              # Assembly hooks and detours
└── Utilities/          # Helper classes

```

## Key Technologies

- **C++20**: Concepts, coroutines, ranges, modules (optional)
- **x64 Assembly**: MASM for hooks and critical paths
- **Detour Library**: NavMesh pathfinding (from BloogBot)
- **MinHook**: Function hooking library

## Building

Requires:
- Visual Studio 2022 or later
- C++20 support enabled
- MASM (included with VS)

## Educational Purpose

This is a learning project for understanding:
- Game client reverse engineering
- Memory manipulation techniques
- AI state machines
- Pathfinding algorithms
- x64 assembly integration

**For use only on private servers with permission.**

## Credits

Architecture inspired by BloogBot (https://github.com/DrewKestell/BloogBot)

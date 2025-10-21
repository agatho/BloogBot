# Architecture Diagram

## System Architecture

```
┌─────────────────────────────────────────────────────────────────────────┐
│                          Host System (Windows)                           │
├─────────────────────────────────────────────────────────────────────────┤
│                                                                          │
│  ┌───────────────────────┐         ┌─────────────────────────────────┐ │
│  │   BotInjector.exe     │────────>│     WoW.exe Process             │ │
│  │  (Standalone EXE)     │ Inject  │                                 │ │
│  └───────────────────────┘         │  ┌───────────────────────────┐  │ │
│           │                         │  │   WoW112Bot.dll           │  │ │
│           │                         │  │                           │  │ │
│           ▼                         │  │  ┌─────────────────────┐  │  │ │
│  ┌───────────────────────┐         │  │  │   Memory Manager    │  │  │ │
│  │  WoW112Bot.dll        │         │  │  │  - Read/Write RAM   │  │  │ │
│  │  (To be injected)     │         │  │  │  - Pointer chains   │  │  │ │
│  └───────────────────────┘         │  │  │  - SEH protection   │  │  │ │
│                                     │  │  └──────────┬──────────┘  │  │ │
│  ┌───────────────────────┐         │  │             ▼             │  │ │
│  │  mmaps/               │         │  │  ┌─────────────────────┐  │  │ │
│  │  - Navigation meshes  │         │  │  │  Object Manager     │  │  │ │
│  │  - 000.mmap           │         │  │  │  - Enumerate objs   │  │  │ │
│  │  - 001.mmap           │         │  │  │  - Filter & cache   │  │  │ │
│  └───────────────────────┘         │  │  │  - Find targets     │  │  │ │
│                                     │  │  └──────────┬──────────┘  │  │ │
└─────────────────────────────────────┘  │             ▼             │  │ │
                                         │  ┌─────────────────────┐  │  │ │
                                         │  │  WoW Functions      │  │  │ │
                                         │  │  - Lua wrapper      │  │  │ │
                                         │  │  - Spell casting    │  │  │ │
                                         │  │  - Movement         │  │  │ │
                                         │  └──────────┬──────────┘  │  │ │
                                         │             ▼             │  │ │
                                         │  ┌─────────────────────┐  │  │ │
                                         │  │  AI State Machine   │  │  │ │
                                         │  │                     │  │  │ │
                                         │  │  ┌───────────────┐  │  │  │ │
                                         │  │  │  Idle State   │  │  │  │ │
                                         │  │  │  - Scan area  │  │  │  │ │
                                         │  │  │  - Find mobs  │  │  │  │ │
                                         │  │  └───────┬───────┘  │  │  │ │
                                         │  │          ▼          │  │  │ │
                                         │  │  ┌───────────────┐  │  │  │ │
                                         │  │  │  Move State   │  │  │  │ │
                                         │  │  │  - Pathfind   │  │  │  │ │
                                         │  │  │  - Navigate   │  │  │  │ │
                                         │  │  └───────┬───────┘  │  │  │ │
                                         │  │          ▼          │  │  │ │
                                         │  │  ┌───────────────┐  │  │  │ │
                                         │  │  │ Combat State  │  │  │  │ │
                                         │  │  │  - Rotation   │  │  │  │ │
                                         │  │  │  - Cooldowns  │  │  │  │ │
                                         │  │  └───────┬───────┘  │  │  │ │
                                         │  │          ▼          │  │  │ │
                                         │  │  ┌───────────────┐  │  │  │ │
                                         │  │  │  Loot State   │  │  │  │ │
                                         │  │  │  - Find loot  │  │  │  │ │
                                         │  │  │  - Take items │  │  │  │ │
                                         │  │  └───────┬───────┘  │  │  │ │
                                         │  │          │          │  │  │ │
                                         │  │          └──────────┼──┘  │ │
                                         │  │                     │     │ │
                                         │  └─────────────────────┘     │ │
                                         │             ▼                │ │
                                         │  ┌─────────────────────┐     │ │
                                         │  │  Bot Profile        │     │ │
                                         │  │  (FrostMageBot)     │     │ │
                                         │  │  - Spell rotation   │     │ │
                                         │  │  - Class logic      │     │ │
                                         │  │  - Cooldown mgmt    │     │ │
                                         │  └─────────────────────┘     │ │
                                         │             ▲                │ │
                                         │             │                │ │
                                         │             ▼                │ │
                                         │  ┌─────────────────────┐     │ │
                                         │  │  Assembly Hooks     │     │ │
                                         │  │  - AsmLuaCall       │     │ │
                                         │  │  - AsmCastSpell     │     │ │
                                         │  │  - AsmReadMemory    │     │ │
                                         │  └──────────┬──────────┘     │ │
                                         └─────────────┼─────────────────┘ │
                                                       ▼                   │
                                         ┌─────────────────────────────┐   │
                                         │  WoW Client Native Code     │   │
                                         │  - Game engine              │   │
                                         │  - Lua VM                   │   │
                                         │  - Rendering                │   │
                                         │  - Network                  │   │
                                         └─────────────────────────────┘   │
                                                                            │
└───────────────────────────────────────────────────────────────────────────┘
```

## Class Hierarchy

```
WoWObject (Base)
    ├─ Properties:
    │   - GUID: uint64
    │   - Position: {x, y, z}
    │   - Rotation: float
    │
    ├─ WoWUnit : WoWObject
    │   ├─ Properties:
    │   │   - Health: uint32
    │   │   - Power: uint32 (Mana/Rage/Energy)
    │   │   - Level: uint32
    │   │   - UnitFlags: enum
    │   │   - Buffs: vector<Buff>
    │   │
    │   ├─ Methods:
    │   │   - GetHealthPercent()
    │   │   - IsDead()
    │   │   - IsHostile()
    │   │   - HasBuff(spellId)
    │   │   - IsCasting()
    │   │
    │   └─ LocalPlayer : WoWUnit
    │       ├─ Properties:
    │       │   - Class: enum
    │       │   - Spells: vector<Spell>
    │       │   - Experience: uint32
    │       │
    │       └─ Methods:
    │           - CastSpell(spellId)
    │           - KnowsSpell(spellId)
    │           - IsFacing(target)
    │
    ├─ WoWGameObject : WoWObject
    │   └─ Chests, doors, quest objects
    │
    └─ WoWItem : WoWObject
        └─ Inventory items
```

## State Machine Flow

```
                 ┌──────────────┐
                 │   BotStart   │
                 └──────┬───────┘
                        ▼
                 ┌──────────────┐
            ┌───>│  IdleState   │<────┐
            │    └──────┬───────┘     │
            │           │             │
            │           ▼             │
            │    ┌──────────────┐     │
            │    │ Find Target? │─No──┘
            │    └──────┬───────┘
            │           │ Yes
            │           ▼
            │    ┌──────────────────┐
            │    │ MoveToTarget     │
            │    │ State            │
            │    └──────┬───────────┘
            │           │
            │           ▼
            │    ┌──────────────┐
            │    │ In Range?    │─No─┐
            │    └──────┬───────┘    │
            │           │ Yes        │
            │           ▼            │
            │    ┌──────────────────┐│
            │    │ CombatState      ││
            │    │ - Execute        ││
            │    │   rotation       ││
            │    │ - Track CDs      ││
            │    │ - Use procs      ││
            │    └──────┬───────────┘│
            │           │            │
            │           ▼            │
            │    ┌──────────────┐   │
            │    │ Target Dead? │───┘
            │    └──────┬───────┘
            │           │ Yes
            │           ▼
            │    ┌──────────────────┐
            │    │ LootState        │
            │    │ - Open corpse    │
            │    │ - Take items     │
            │    └──────┬───────────┘
            │           │
            │           ▼
            │    ┌──────────────┐
            │    │ Need Rest?   │─No──┐
            │    └──────┬───────┘     │
            │           │ Yes         │
            │           ▼             │
            │    ┌──────────────────┐ │
            │    │ RestState        │ │
            │    │ - Eat/Drink      │ │
            │    │ - Recover mana   │ │
            │    └──────┬───────────┘ │
            │           │             │
            │           ▼             │
            │    ┌──────────────┐     │
            │    │ Rested?      │─────┘
            │    └──────┬───────┘
            │           │ Yes
            └───────────┘
```

## Memory Layout Example

```
WoW.exe Base: 0x00007FF700000000

Player Pointer Chain:
0x00007FF702A3B4C0 (LocalPlayerBase)
    ↓
0x000001A2B3C4D5E6 (Player Object)
    ├─ +0x00: GUID          = 0x0000000012345678
    ├─ +0x10: Descriptor*   = 0x000001A2B3C4E000
    │     ├─ +0x00: Health      = 15234
    │     ├─ +0x04: MaxHealth   = 18500
    │     ├─ +0x20: Mana        = 12000
    │     └─ +0x24: MaxMana     = 15000
    ├─ +0x20: Position_X    = 123.456
    ├─ +0x24: Position_Y    = 789.012
    ├─ +0x28: Position_Z    = 34.567
    ├─ +0x2C: Rotation      = 1.234
    ├─ +0x40: TargetGUID    = 0x0000000087654321
    ├─ +0x60: CastingSpellID = 116 (Frostbolt)
    └─ +0x100: BuffArray*   = 0x000001A2B3C5F000
          ├─ [0]: SpellID=12472, Duration=20000 (Icy Veins)
          ├─ [1]: SpellID=44544, Duration=5000  (Fingers of Frost)
          └─ ...
```

## Data Flow

```
User Input (Console)
    ↓
BotApplication::ProcessCommands()
    ↓
Bot::Start()
    ↓
StateMachine::PushState(IdleState)
    ↓
Main Loop (30 FPS):
    │
    ├─> ObjectManager::RefreshObjects()
    │       ↓
    │   Read WoW Memory (via MemoryManager)
    │       ↓
    │   Parse Objects (GUID, Type, etc.)
    │       ↓
    │   Cache in vectors
    │
    ├─> StateMachine::Update()
    │       ↓
    │   CurrentState::Update()
    │       ↓
    │   ┌─> IdleState::Update()
    │   │       ↓
    │   │   Find hostile units
    │   │       ↓
    │   │   PushState(MoveToTarget)
    │   │
    │   ├─> MoveToTargetState::Update()
    │   │       ↓
    │   │   Calculate path
    │   │       ↓
    │   │   Move along path
    │   │       ↓
    │   │   PushState(Combat)
    │   │
    │   └─> CombatState::Update()
    │           ↓
    │       Execute rotation
    │           ↓
    │       WoWFunctions::CastSpell()
    │           ↓
    │       AsmCastSpell (Assembly)
    │           ↓
    │       WoW Client Function
    │           ↓
    │       Spell cast in-game!
    │
    └─> sleep(33ms)  // 30 FPS
```

## Build Process

```
CMake Configuration
    ↓
Generate Visual Studio Solution
    ↓
Compile C++20 Source Files
    │
    ├─ Core/ (Static Library)
    │   ├─ Memory/*.hpp
    │   ├─ Objects/*.hpp
    │   └─ Functions/*.hpp
    │
    ├─ AI/ (Static Library)
    │   ├─ BotState.hpp
    │   ├─ States/*.hpp
    │   └─ Profiles/*.hpp
    │
    └─ Hooks/ (MASM Assembly)
        └─ WoWFunctions.asm → .obj
    ↓
Link Everything
    ↓
┌─────────────────────┬─────────────────────┐
│                     │                     │
▼                     ▼                     ▼
WoW112Bot.dll    BotInjector.exe    (mmaps/)
```

## Execution Flow

```
1. User runs BotInjector.exe
       ↓
2. Injector finds WoW.exe process (FindProcessByName)
       ↓
3. Injector allocates memory in WoW process
       ↓
4. Injector writes DLL path to WoW memory
       ↓
5. Injector creates remote thread → LoadLibraryA
       ↓
6. WoW loads WoW112Bot.dll
       ↓
7. DllMain(DLL_PROCESS_ATTACH) called
       ↓
8. CreateThread(BotThread)
       ↓
9. BotThread → BotApplication::Run()
       ↓
10. Initialize all systems
       ↓
11. Main bot loop starts (30 FPS)
       ↓
12. User types commands in console
       ↓
13. Bot executes actions in WoW
```

## Assembly Calling Convention (x64)

```
WoW Lua Function Call:
    C++:
        WoWFunctions::LuaCall("CastSpellByName('Frostbolt')");

    Assembly (WoWFunctions.asm):
        AsmLuaCall proc
            ; RCX = pointer to Lua string
            ; RDX = WoW function address

            push rbp
            mov rbp, rsp
            sub rsp, 20h        ; Shadow space (required x64 ABI)

            ; Save non-volatile registers
            push rbx
            push rsi
            ; ... etc

            ; RCX already contains first argument (Lua code)
            ; Set up other args if needed
            xor r8, r8          ; Third param = NULL

            call rdx            ; Call WoW function

            ; Restore registers
            pop rsi
            pop rbx

            add rsp, 20h
            pop rbp
            ret
        AsmLuaCall endp

    In WoW:
        → LuaVM executes "CastSpellByName('Frostbolt')"
        → Frostbolt spell is cast!
```

## Key Differences: BloogBot vs WoW112Bot

```
┌──────────────────┬──────────────────┬──────────────────────┐
│    Feature       │   BloogBot       │    WoW112Bot         │
├──────────────────┼──────────────────┼──────────────────────┤
│ Language         │ C# + C++         │ Pure C++20 + ASM     │
│ Runtime          │ .NET CLR         │ Native               │
│ Injection        │ CLR Hosting      │ DLL LoadLibrary      │
│ Type Safety      │ Runtime          │ Compile-time         │
│ Performance      │ ~10ms/frame      │ ~0.5ms/frame         │
│ Memory Size      │ ~50MB            │ ~5MB                 │
│ Build System     │ MSBuild          │ CMake                │
│ Concepts         │ Generics         │ C++20 Concepts       │
│ Assembly         │ Hidden (P/Invoke)│ First-class          │
│ Learning Curve   │ Medium           │ Steep (but worth it!)│
└──────────────────┴──────────────────┴──────────────────────┘
```

This architecture provides a clean, modern, educational framework for building WoW bots!

# Memory Offset Finding Guide for WoW 11.2

This guide teaches you how to find memory offsets for your WoW 11.2 private server.

## Tools You'll Need

### Essential Tools

1. **Cheat Engine** (https://www.cheatengine.org/)
   - Memory scanning and pointer analysis
   - Free and widely used

2. **x64dbg** (https://x64dbg.com/)
   - Debugger for analyzing functions
   - Alternative: WinDbg, IDA Pro

3. **ReClass.NET** (https://github.com/ReClassNET/ReClass.NET)
   - Memory structure visualization
   - Essential for mapping classes

### Optional Tools

- **IDA Pro / Ghidra** - Static analysis of WoW.exe
- **Process Hacker** - View memory regions
- **HxD** - Hex editor for binary analysis

## Step-by-Step Offset Finding

### 1. Finding Player Base Address

This is the most important offset - everything starts here.

#### Using Cheat Engine:

1. **Attach Cheat Engine to WoW.exe**

2. **Scan for your health**
   ```
   - Value Type: 4 Bytes
   - Scan Type: Exact Value
   - Value: <your current health>
   - Click "First Scan"
   ```

3. **Take damage or heal**
   - Let your health change
   - Scan for new health value
   - Repeat until you have 1-10 addresses

4. **Pointer scan**
   ```
   - Right-click the health address
   - "Pointer scan for this address"
   - Max level: 5
   - Max different offsets: 3
   - Click OK and wait
   ```

5. **Find static pointer**
   ```
   - Look for pointers starting with "Wow.exe+XXXXXX"
   - These are static (don't change on restart)
   - Test by restarting WoW and verifying
   ```

6. **Record the offset chain**
   ```
   Example result:
   "Wow.exe"+2A3B4C0 → +10 → +58 → +20 = Health

   This means:
   LocalPlayerBase = 0x2A3B4C0
   Health offset = Last offset in chain (+20)
   ```

### 2. Finding Object Manager

The ObjectManager contains all visible entities.

#### Method 1: Pattern Scanning

1. **In x64dbg, attach to WoW.exe**

2. **Search for object enumeration pattern**
   ```
   Common patterns (x64):
   48 8B 0D ?? ?? ?? ?? 48 85 C9 74 ?? 8B 05
   (MOV RCX, [ObjectManagerPtr])
   ```

3. **Find the referenced address**
   ```
   - The ?? ?? ?? ?? are relative offsets
   - Calculate: InstructionAddress + RelativeOffset + InstructionLength
   ```

4. **Verify by reading**
   ```
   - Read the pointer in Cheat Engine
   - Should point to first object in world
   - Compare GUID with your player GUID
   ```

#### Method 2: Following Function Calls

1. **Find `EnumerateVisibleObjects` function**
   ```
   - This function is called every frame
   - Search for string "EnumerateVisibleObjects" (if debugging symbols exist)
   - Or find by call frequency analysis
   ```

2. **Set breakpoint in x64dbg**
   ```
   - Break when function is called
   - Inspect RCX (first parameter, usually object manager)
   ```

3. **Trace back to static pointer**

### 3. Mapping Player Structure with ReClass.NET

1. **Create new project in ReClass.NET**

2. **Add class "LocalPlayer"**

3. **Set base address to your player address**
   ```
   - From Cheat Engine, copy player base
   - Paste in ReClass.NET address field
   ```

4. **Map known values**
   ```
   Offset 0x00: GUID (uint64) - Copy from WoW character panel
   Offset 0x??: Health (uint32) - See in-game
   Offset 0x??: Max Health (uint32)
   Offset 0x??: Mana (uint32)
   Offset 0x??: Position X (float)
   Offset 0x??: Position Y (float)
   Offset 0x??: Position Z (float)
   ```

5. **Use "Change Value" in Cheat Engine to find positions**
   ```
   - Teleport or move in-game
   - Scan for changed float values
   - Position values change frequently
   ```

6. **Export structure**
   ```
   - File → Export → C++ Header
   - Copy offsets to Offsets.hpp
   ```

### 4. Finding Function Addresses

#### Lua Call Function

1. **String search in x64dbg**
   ```
   - Right-click → Search → String references
   - Search for "CastSpellByName" or other Lua function
   ```

2. **Find function that processes Lua**
   ```
   - Usually named "FrameScript::Execute" or similar
   - Takes string parameter
   - Look for call patterns
   ```

3. **Get function address**
   ```
   - Note the function start address
   - Calculate offset: FunctionAddr - WowBaseAddr
   ```

#### Cast Spell Function

1. **Set action bar spell**
   - Put a spell on your action bar

2. **In Cheat Engine, set hotkey breakpoint**
   ```
   - Tools → Hotkeys → Add Hotkey
   - Set to your spell keybind
   - Action: "Break and Trace"
   ```

3. **Press spell key while attached in x64dbg**
   ```
   - Will break on spell cast
   - Step through to find CastSpell function
   ```

4. **Alternative: Search for spell ID**
   ```
   - Scan for your spell ID (4 bytes)
   - Set write breakpoint
   - Cast spell
   - Find function that writes spell ID
   ```

### 5. Finding Unit Offsets

Follow same process as player, but for target:

1. **Target an NPC**
2. **Scan for NPC health**
3. **Pointer scan back to ObjectManager**
4. **Map structure in ReClass.NET**

Common unit structure (may vary):
```cpp
struct WoWUnit {
    0x00: GUID (uint64)
    0x10: DescriptorPtr (uint64*)
        → 0x00: Health (uint32)
        → 0x04: MaxHealth (uint32)
        → 0x20: Power (uint32)
        → 0x24: MaxPower (uint32)
    0x20: Position_X (float)
    0x24: Position_Y (float)
    0x28: Position_Z (float)
    0x40: TargetGUID (uint64)
    0x60: CastingSpellID (uint32)
};
```

## Example Offset Discovery Session

```
Session: Finding Player Position

1. Start WoW, note position in-game: X=123.45
2. Cheat Engine: Scan Float, value 123.45
3. Move character, position now: X=125.67
4. Cheat Engine: Next scan, 125.67
5. Result: 3 addresses found
6. Pointer scan each address
7. Find static pointer: "Wow.exe"+1A2B3C4 → +18 → +A0 = Position_X
8. Verify: Position_Y at +A4, Position_Z at +A8
9. Record in Offsets.hpp:

   namespace Player {
       constexpr uintptr_t LocalPlayerBase = 0x1A2B3C4;
       constexpr uintptr_t Position_X = 0xA0;
       constexpr uintptr_t Position_Y = 0xA4;
       constexpr uintptr_t Position_Z = 0xA8;
   }
```

## Validating Offsets

After finding offsets, validate them:

### Test Program

```cpp
#include <iostream>
#include <Windows.h>

int main() {
    auto base = GetModuleHandleA(nullptr);
    auto playerPtr = *(uintptr_t*)((uintptr_t)base + 0x1A2B3C4);
    auto health = *(uint32_t*)(playerPtr + 0x20);
    auto posX = *(float*)(playerPtr + 0xA0);

    std::cout << "Health: " << health << std::endl;
    std::cout << "Position X: " << posX << std::endl;

    return 0;
}
```

Compile and inject this to verify offsets work.

## Common Patterns by WoW Version

### Vanilla (1.12.1)
- ObjectManager: Usually a global pointer
- Objects: Linked list with NextObject pointers

### TBC (2.4.3)
- ObjectManager: Callback-based enumeration
- Different calling convention for EnumerateVisibleObjects

### WotLK (3.3.5)
- Descriptor-based system
- Separate descriptor blocks for different data

### Retail / 11.2
- Heavily obfuscated
- Frequent updates change offsets
- May use encryption for critical values
- Requires pattern scanning instead of static offsets

## Tips & Tricks

### Surviving Patches

1. **Use pattern scanning**
   ```cpp
   // Instead of:
   const uintptr_t offset = 0x1A2B3C4;

   // Use:
   const char* pattern = "48 8B 0D ?? ?? ?? ?? 48 85 C9";
   uintptr_t offset = FindPattern(pattern);
   ```

2. **Signature-based searching**
   - More resilient to minor patches
   - Update patterns instead of offsets

### Dealing with Obfuscation

- **XOR encryption**: Health = RealHealth ^ EncryptionKey
  - Find key by comparing expected vs actual values

- **Pointer obfuscation**: Pointer = (Obfuscated >> 3) ^ Key
  - Reverse engineer the deobfuscation function

### Debugging Tips

1. **Always verify with fresh game restart**
2. **Test with multiple characters/servers**
3. **Document your findings** (comment your code!)
4. **Keep old offset versions** for reference
5. **Join private server communities** - others may share info

## Updating Offsets.hpp

After finding all offsets:

```cpp
// WoW112Bot/Core/Memory/Offsets.hpp

namespace WoW::Offsets {

namespace Player {
    constexpr uintptr_t LocalPlayerBase = 0x12345678; // Found value
    constexpr uintptr_t Position_X = 0xA0;
    constexpr uintptr_t Position_Y = 0xA4;
    constexpr uintptr_t Position_Z = 0xA8;
    constexpr uintptr_t Health = 0x20;
    constexpr uintptr_t MaxHealth = 0x24;
    // ... etc
}

} // namespace WoW::Offsets
```

## Resources

- **OwnedCore Forums**: https://www.ownedcore.com/
- **UnknownCheats**: https://www.unknowncheats.me/
- **MMOwned**: Memory hacking discussions
- **Private Server Discord**: Ask community

## Legal & Ethical Note

- **Only use on private servers you have permission to use**
- **Never use on retail WoW** (violates ToS)
- **Respect server rules**
- **This is for educational purposes**

---

**Good luck finding your offsets! It's detective work, but very rewarding when everything clicks together.**

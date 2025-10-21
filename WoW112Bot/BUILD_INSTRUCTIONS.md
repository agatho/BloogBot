# Build Instructions for WoW 11.2 Bot

## Prerequisites

### Required Software

1. **Visual Studio 2022** (or later)
   - Install the "Desktop development with C++" workload
   - Ensure MASM (x64) is installed
   - Install CMake tools for Visual Studio

2. **CMake** (3.20 or later)
   - Download from https://cmake.org/download/
   - Or use Visual Studio's built-in CMake

3. **Git** (optional, for version control)

### System Requirements

- **OS**: Windows 10/11 (64-bit)
- **Architecture**: x64 only
- **RAM**: 4GB minimum
- **Disk**: 500MB for build artifacts

## Building with Visual Studio 2022

### Method 1: Visual Studio CMake Integration (Recommended)

1. **Open the project folder**
   ```
   File → Open → Folder...
   Select the WoW112Bot folder
   ```

2. **Configure CMake**
   - Visual Studio will automatically detect `CMakeLists.txt`
   - Wait for CMake configuration to complete
   - Check the Output window for any errors

3. **Select build configuration**
   - In the toolbar, select `x64-Debug` or `x64-Release`

4. **Build the project**
   ```
   Build → Build All
   ```
   Or press `Ctrl+Shift+B`

5. **Output location**
   ```
   out/build/x64-Debug/bin/WoW112Bot.dll
   out/build/x64-Debug/bin/BotInjector.exe
   ```

### Method 2: Command Line Build

1. **Open Developer Command Prompt for VS 2022**
   - Start Menu → Visual Studio 2022 → Developer Command Prompt

2. **Navigate to project directory**
   ```cmd
   cd C:\path\to\WoW112Bot
   ```

3. **Create build directory**
   ```cmd
   mkdir build
   cd build
   ```

4. **Generate Visual Studio solution**
   ```cmd
   cmake .. -G "Visual Studio 17 2022" -A x64
   ```

5. **Build the project**
   ```cmd
   cmake --build . --config Release
   ```

6. **Output location**
   ```
   build/bin/Release/WoW112Bot.dll
   build/bin/Release/BotInjector.exe
   ```

## Building with standalone CMake + Ninja (Advanced)

```cmd
# Install Ninja build system
choco install ninja

# Configure with Ninja
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build build

# Output in build/bin/
```

## Troubleshooting

### CMake can't find compiler

**Error**: "Could not find C++ compiler"

**Solution**:
- Ensure Visual Studio 2022 is installed with C++ workload
- Open "x64 Native Tools Command Prompt for VS 2022"
- Run cmake from that prompt

### MASM errors

**Error**: "Could not find assembler ml64.exe"

**Solution**:
```cmd
# Find ml64.exe (usually in):
C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\<version>\bin\Hostx64\x64\ml64.exe

# Add to PATH or use Developer Command Prompt
```

### C++20 features not available

**Error**: "std::generator not found" or similar

**Solution**:
- Update to Visual Studio 2022 17.5 or later
- Some C++23 features like `std::generator` may require enabling experimental features
- Alternatively, use a custom coroutine generator implementation

### Linker errors

**Error**: "unresolved external symbol AsmLuaCall"

**Solution**:
- Ensure `WoWFunctions.asm` is included in the project
- Check that MASM is enabled: `enable_language(ASM_MASM)`
- Verify assembly file is set to use MASM (right-click → Properties → Item Type → Microsoft Macro Assembler)

## Verification

After successful build, you should have:

```
bin/
├── WoW112Bot.dll      (~200KB)
├── BotInjector.exe    (~100KB)
└── mmaps/             (optional navigation meshes)
    ├── 000.mmap
    ├── 001.mmap
    └── ...
```

## Next Steps

1. **Find Memory Offsets** - See `OFFSET_FINDING_GUIDE.md`
2. **Configure Bot** - Edit `Core/Memory/Offsets.hpp`
3. **Test Injection** - Run `BotInjector.exe` with WoW running
4. **Customize Bot** - Create your own bot profile

## Clean Build

To start fresh:

```cmd
# Delete build directory
rd /s /q build
rd /s /q out

# Rebuild
cmake -B build
cmake --build build --config Release
```

## Release Build Optimization

For maximum performance:

```cmd
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_FLAGS="/O2 /GL /LTCG"
cmake --build build --config Release
```

Optimization flags:
- `/O2` - Maximum optimization
- `/GL` - Whole program optimization
- `/LTCG` - Link-time code generation
- `/arch:AVX2` - Use AVX2 instructions (if supported)

cmake_minimum_required(VERSION 3.20)
project(WoW112Bot CXX ASM_MASM)

# Require C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable MASM for assembly files
enable_language(ASM_MASM)

# Build for x64 only
if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "This project requires 64-bit compilation (x64)")
endif()

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /WX)  # High warning level, warnings as errors
    add_compile_options(/MP)      # Multi-processor compilation

    # Enable C++20 features
    add_compile_options(/std:c++20)

    # Assembly flags for MASM
    set(CMAKE_ASM_MASM_FLAGS "${CMAKE_ASM_MASM_FLAGS} /nologo")
endif()

# Core library (shared code)
add_library(BotCore STATIC
    # Memory
    Core/Memory/MemoryManager.hpp
    Core/Memory/Offsets.hpp

    # Objects
    Core/Objects/WoWObject.hpp
    Core/Objects/WoWUnit.hpp
    Core/Objects/LocalPlayer.hpp
    Core/Objects/ObjectManager.hpp

    # Functions
    Core/Functions/WoWFunctions.hpp

    # Navigation
    Core/Navigation/PathFinder.hpp

    # AI
    AI/BotState.hpp
    AI/States/IdleState.hpp
    AI/States/CombatState.hpp
    AI/States/MoveToTargetState.hpp

    # Profiles
    AI/Profiles/FrostMageBot.hpp

    # Hooks
    Hooks/FunctionHooking.hpp
)

# Assembly files for bot DLL
add_library(BotAsm OBJECT
    Hooks/WoWFunctions.asm
)

# Main Bot DLL
add_library(WoW112Bot SHARED
    BotMain.cpp
    $<TARGET_OBJECTS:BotAsm>
)

target_link_libraries(WoW112Bot PRIVATE BotCore)

# Injector executable
add_executable(BotInjector
    Injector/Main.cpp
    Injector/DllInjector.hpp
)

# Link Windows libraries
target_link_libraries(WoW112Bot PRIVATE
    kernel32
    user32
)

target_link_libraries(BotInjector PRIVATE
    kernel32
    user32
    tlhelp32
)

# Optional: Add Detour navigation library
# You can port the Navigation folder from BloogBot here
# add_subdirectory(Navigation)
# target_link_libraries(WoW112Bot PRIVATE Navigation)

# Optional: Add MinHook for more advanced hooking
# find_package(minhook CONFIG)
# if(minhook_FOUND)
#     target_link_libraries(WoW112Bot PRIVATE minhook::minhook)
# endif()

# Installation
install(TARGETS WoW112Bot BotInjector
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
)

# Copy mmaps folder if it exists
if(EXISTS "${CMAKE_SOURCE_DIR}/mmaps")
    install(DIRECTORY "${CMAKE_SOURCE_DIR}/mmaps" DESTINATION bin)
endif()

# Print configuration
message(STATUS "WoW 11.2 Bot Configuration:")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Output Directory: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")

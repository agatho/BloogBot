; x64 Assembly stubs for calling WoW client functions
; Assemble with MASM (ml64.exe)

.code

; ============================================================================
; Lua Call Function
; void AsmLuaCall(const char* luaCode, uintptr_t funcAddr)
; RCX = luaCode pointer
; RDX = function address
; ============================================================================
AsmLuaCall proc
    push rbp
    mov rbp, rsp
    sub rsp, 20h        ; Shadow space

    ; Save registers
    push rbx
    push rsi
    push rdi
    push r12
    push r13
    push r14
    push r15

    ; Prepare arguments for WoW function
    ; WoW's Lua call is typically: __fastcall void LuaCall(const char* code, const char* unused)
    ; RCX already contains luaCode
    mov r8, 0           ; Third param (usually unused/null)
    lea r9, [rsp+30h]   ; Fourth param placeholder

    ; Call the WoW function
    call rdx

    ; Restore registers
    pop r15
    pop r14
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbx

    add rsp, 20h
    pop rbp
    ret
AsmLuaCall endp

; ============================================================================
; Cast Spell Function
; void AsmCastSpell(uint32_t spellId, uintptr_t funcAddr)
; ECX = spellId (32-bit)
; RDX = function address
; ============================================================================
AsmCastSpell proc
    push rbp
    mov rbp, rsp
    sub rsp, 20h

    push rbx
    push rsi
    push rdi
    push r12
    push r13
    push r14
    push r15

    ; Move spellId to appropriate register
    mov r8d, ecx        ; SpellID in r8d (32-bit)
    xor r9, r9          ; Clear r9 for any additional params

    ; Call the function
    call rdx

    pop r15
    pop r14
    pop r13
    pop r12
    pop rdi
    pop rsi
    pop rbx

    add rsp, 20h
    pop rbp
    ret
AsmCastSpell endp

; ============================================================================
; Enumerate Objects Callback Hook
; This hooks the EnumerateVisibleObjects function
; ============================================================================
; Original function signature (example - adjust based on actual WoW version):
; void __fastcall EnumerateVisibleObjects(uintptr_t callback, int filter)

; Global variable to store the original function address
public g_OriginalEnumerate
.data
g_OriginalEnumerate dq 0

.code

; Our hook function
EnumerateObjectsHook proc
    push rbp
    mov rbp, rsp
    sub rsp, 30h

    ; Save all volatile registers
    push rax
    push rcx
    push rdx
    push r8
    push r9
    push r10
    push r11

    ; Call our C++ callback handler here
    ; extern "C" void OnEnumerateObjects(uintptr_t callback, int filter);
    ; This would be defined in C++ code
    ; call OnEnumerateObjects

    ; Restore registers
    pop r11
    pop r10
    pop r9
    pop r8
    pop rdx
    pop rcx
    pop rax

    add rsp, 30h
    pop rbp

    ; Jump to original function
    jmp qword ptr [g_OriginalEnumerate]
EnumerateObjectsHook endp

; ============================================================================
; Direct Memory Read (bypasses some protections)
; T AsmReadMemory<T>(uintptr_t address)
; ============================================================================
AsmReadMemory64 proc
    mov rax, [rcx]      ; Read 64-bit value from address in RCX
    ret
AsmReadMemory64 endp

AsmReadMemory32 proc
    mov eax, [rcx]      ; Read 32-bit value
    ret
AsmReadMemory32 endp

AsmReadMemory16 proc
    movzx eax, word ptr [rcx]  ; Read 16-bit value
    ret
AsmReadMemory16 endp

AsmReadMemory8 proc
    movzx eax, byte ptr [rcx]  ; Read 8-bit value
    ret
AsmReadMemory8 endp

; ============================================================================
; Direct Memory Write
; void AsmWriteMemory<T>(uintptr_t address, T value)
; ============================================================================
AsmWriteMemory64 proc
    mov [rcx], rdx      ; Write 64-bit value
    ret
AsmWriteMemory64 endp

AsmWriteMemory32 proc
    mov [rcx], edx      ; Write 32-bit value
    ret
AsmWriteMemory32 endp

; ============================================================================
; Get current instruction pointer (useful for relative addressing)
; ============================================================================
AsmGetRIP proc
    lea rax, [rip]
    ret
AsmGetRIP endp

end

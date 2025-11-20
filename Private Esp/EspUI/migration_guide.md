# Migration Guide: Replace All Detectable APIs

## Critical: Replace These Functions

### ❌ REMOVE (Detectable):
- `ReadProcessMemory()` → Use `stealth_memory::read_memory()`
- `WriteProcessMemory()` → Use `stealth_memory::write_memory()`
- `VirtualProtect()` → Use `stealth_memory::protect_memory()`
- `VirtualAlloc()` → Use `stealth_memory::allocate_memory()`
- `VirtualFree()` → Use `stealth_memory::free_memory()`
- `CreateToolhelp32Snapshot()` → Use kernel driver enumeration
- `OpenProcess()` → Use `stealth_memory::get_process_handle()`
- `GetModuleHandle()` → Use `stealth_memory::get_module_base()`
- `GetProcAddress()` → Use pattern scanning

### ✅ USE (Stealth):
- `stealth_memory::read_memory()` - Kernel driver
- `stealth_memory::write_memory()` - Kernel driver
- `stealth_memory::protect_memory()` - Kernel driver
- `stealth_memory::allocate_memory()` - Kernel driver
- `stealth_dx11::hook_present_stealth()` - No VirtualProtect
- `syscalls::NtReadVirtualMemory_syscall()` - Direct syscall

## Files That Need Updates:

1. **Line.cpp** - Replace ReadProcessMemory calls
2. **Camera.cpp** - Replace all API calls
3. **Entity.cpp** - Replace VirtualAlloc
4. **Visuals.cpp** - Replace CreateToolhelp32Snapshot
5. **Globals.h** - Replace ReadProcessMemory/WriteProcessMemory
6. **Hook.cpp** - Already updated to use stealth methods

## Example Migration:

### Before (Detectable):
```cpp
ReadProcessMemory(pHandle, address, &value, sizeof(value), NULL);
```

### After (Stealth):
```cpp
stealth_memory::read_memory(reinterpret_cast<uintptr_t>(address), &value, sizeof(value));
```


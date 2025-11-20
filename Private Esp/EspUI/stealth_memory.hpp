#pragma once
#include <windows.h>
#include <cstdint>

// Stealth memory operations - no detectable API calls
namespace stealth_memory
{
	// Read memory using kernel driver (no ReadProcessMemory)
	bool read_memory(uintptr_t address, void* buffer, size_t size);
	
	// Write memory using kernel driver (no WriteProcessMemory)
	bool write_memory(uintptr_t address, const void* buffer, size_t size);
	
	// Allocate memory stealthily (no VirtualAlloc)
	void* allocate_memory(size_t size);
	
	// Free memory stealthily (no VirtualFree)
	bool free_memory(void* address);
	
	// Protect memory stealthily (no VirtualProtect)
	bool protect_memory(void* address, size_t size, DWORD protection);
	
	// Get process handle stealthily (no OpenProcess)
	HANDLE get_process_handle(DWORD process_id);
	
	// Get module base stealthily
	uintptr_t get_module_base(const char* module_name);
	
	// Pattern scan without detectable APIs
	uintptr_t pattern_scan(uintptr_t start, size_t size, const char* pattern, const char* mask);
}


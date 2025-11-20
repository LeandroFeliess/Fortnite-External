#pragma once
#include <ntifs.h>

// Hypervisor-level bypass techniques
// These require VMX/SVM support
namespace hypervisor_bypass
{
	// Check if hypervisor is available
	bool is_hypervisor_available();
	
	// Initialize hypervisor bypass
	bool initialize_hypervisor_bypass();
	
	// Read memory using hypervisor (undetectable)
	NTSTATUS hypervisor_read_memory(HANDLE process_id, PVOID address, PVOID buffer, SIZE_T size);
	
	// Write memory using hypervisor (undetectable)
	NTSTATUS hypervisor_write_memory(HANDLE process_id, PVOID address, PVOID buffer, SIZE_T size);
	
	// Hide from hypervisor monitoring
	bool hide_from_hypervisor();
	
	// Bypass hypervisor-based anti-cheat
	bool bypass_hypervisor_anticheat();
}


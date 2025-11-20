#pragma once
#include <ntifs.h>

// Advanced physical memory access with maximum stealth
namespace physical_memory_stealth
{
	// Use indirect physical memory access (harder to detect)
	NTSTATUS indirect_physical_read(PVOID physical_address, PVOID buffer, SIZE_T size);
	
	// Use DMA-like access (undetectable)
	NTSTATUS dma_style_read(PVOID virtual_address, PVOID buffer, SIZE_T size);
	
	// Use memory-mapped I/O (MMIO) for stealth
	NTSTATUS mmio_read(PVOID address, PVOID buffer, SIZE_T size);
	
	// Use hypervisor for physical memory (if available)
	NTSTATUS hypervisor_physical_read(PVOID address, PVOID buffer, SIZE_T size);
	
	// Add noise to physical memory access (hide patterns)
	void add_physical_memory_noise();
	
	// Use randomized physical memory access
	NTSTATUS randomized_physical_read(PVOID address, PVOID buffer, SIZE_T size);
	
	// Initialize physical memory stealth
	bool initialize_physical_memory_stealth();
}


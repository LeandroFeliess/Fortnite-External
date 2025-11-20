#pragma once
#include <ntifs.h>
#include <ntddk.h>
#include <cstdint>

namespace advanced_memory
{
	// Physical memory reading (stealth)
	NTSTATUS read_physical_memory(PVOID physical_address, PVOID buffer, SIZE_T size, PSIZE_T bytes_read);
	
	// Virtual memory reading with stealth
	NTSTATUS read_virtual_memory(HANDLE process_id, PVOID virtual_address, PVOID buffer, SIZE_T size, PSIZE_T bytes_read);
	
	// Virtual memory writing with stealth
	NTSTATUS write_virtual_memory(HANDLE process_id, PVOID virtual_address, PVOID buffer, SIZE_T size, PSIZE_T bytes_written);
	
	// Pattern scanning in memory
	PVOID scan_pattern(PVOID base_address, SIZE_T region_size, const char* pattern, const char* mask);
	
	// Get process base address
	NTSTATUS get_process_base(HANDLE process_id, PVOID* base_address);
}


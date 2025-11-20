#pragma once
#include <ntifs.h>
#include <ntddk.h>

namespace stealth
{
	// Hide driver from module list
	void hide_driver(PDRIVER_OBJECT driver_object);
	
	// Unlink process from process list
	void unlink_process(PEPROCESS process);
	
	// Hide threads
	void hide_threads(PEPROCESS process);
	
	// Clear callbacks
	void clear_callbacks();
	
	// Remove hooks detection
	void remove_hook_detection();
	
	// Stealth memory operations
	NTSTATUS stealth_read_memory(HANDLE process_id, PVOID address, PVOID buffer, SIZE_T size);
	NTSTATUS stealth_write_memory(HANDLE process_id, PVOID address, PVOID buffer, SIZE_T size);
}


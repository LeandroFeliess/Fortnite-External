#pragma once
#include <windows.h>
#include <cstdint>
#include <string>

// Stealth process operations - no detectable API calls
namespace stealth_process
{
	// Driver handle (would be initialized elsewhere)
	extern HANDLE g_driver_handle;

	struct ProcessInfo
	{
		DWORD process_id;
		DWORD thread_count;
		char process_name[260];
	};

	struct ProcessEnumRequest
	{
		char process_name[260];
		DWORD process_id;
		uint32_t operation; // 0 = find by name, 1 = get thread count
	};

	// Find process ID by name using kernel driver (no CreateToolhelp32Snapshot)
	DWORD find_process_id(const char* process_name);

	// Get thread count for process using kernel driver (no CreateToolhelp32Snapshot)
	DWORD get_thread_count(DWORD process_id);

	// Get process handle using kernel driver (no OpenProcess)
	HANDLE get_process_handle(DWORD process_id);
}


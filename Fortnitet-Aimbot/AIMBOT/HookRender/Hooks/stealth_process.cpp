#include "stealth_process.hpp"
#include <windows.h>
#include <cstring>

namespace stealth_process
{
	// Driver handle (would be initialized elsewhere)
	HANDLE g_driver_handle = nullptr;

	DWORD find_process_id(const char* process_name)
	{
		if (!g_driver_handle || !process_name)
			return 0;

		ProcessEnumRequest request = {};
		strncpy_s(request.process_name, sizeof(request.process_name), process_name, _TRUNCATE);
		request.operation = 0; // Find by name
		request.process_id = 0;

		DWORD bytes_returned = 0;
		// Use DeviceIoControl with custom IOCTL
		// This bypasses CreateToolhelp32Snapshot hooks
		if (DeviceIoControl(g_driver_handle, 0x80002020,
			&request, sizeof(request),
			&request, sizeof(request),
			&bytes_returned, nullptr))
		{
			return request.process_id;
		}

		return 0;
	}

	DWORD get_thread_count(DWORD process_id)
	{
		if (!g_driver_handle || process_id == 0)
			return 0;

		ProcessEnumRequest request = {};
		request.process_id = process_id;
		request.operation = 1; // Get thread count

		DWORD thread_count = 0;
		DWORD bytes_returned = 0;
		
		if (DeviceIoControl(g_driver_handle, 0x80002024,
			&request, sizeof(request),
			&thread_count, sizeof(thread_count),
			&bytes_returned, nullptr))
		{
			return thread_count;
		}

		return 0;
	}

	HANDLE get_process_handle(DWORD process_id)
	{
		if (!g_driver_handle || process_id == 0)
			return nullptr;

		struct ProcessHandleRequest
		{
			DWORD process_id;
			HANDLE process_handle;
		} request = { process_id, nullptr };

		DWORD bytes_returned = 0;
		
		if (DeviceIoControl(g_driver_handle, 0x80002028,
			&request, sizeof(request),
			&request, sizeof(request),
			&bytes_returned, nullptr))
		{
			return request.process_handle;
		}

		return nullptr;
	}
}


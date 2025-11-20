#pragma once
#include "Engine.h"
#include "Entity.h"

extern  C_BaseEntity* g_pLocalEntity;
extern  C_Engine* g_pEngine;
extern  C_Camera* g_pCamera;

extern uintptr_t	g_pOffCamera;
extern uintptr_t   	g_pOffStatus;
extern uintptr_t   	g_pOffGame;
extern uintptr_t   	g_pOffProfile;
extern uintptr_t   	g_pOffFOV;
extern uintptr_t   	g_pOffChams;
extern uintptr_t   	g_pOffSettings;

namespace Globals
{
	extern uintptr_t Base;
	void HackInit();
	extern int g_iWindowWidth;
	extern int g_iWindowHeight;

	extern bool PressedKeys[256];
	
}

	const NTSTATUS SendRequest(const UINT type, const PVOID args) {
		std::scoped_lock lock(isuse);
		REQUEST_DATA req;
		NTSTATUS status;
		req.MaggicCode = &this->MAGGICCODE;
		req.Type = type;
		req.Arguments = args;
		req.Status = &status;
		memcpy(this->SharedBuffer, &req, sizeof(REQUEST_DATA));
		FlushFileBuffers(this->hDriver);
		return status;
	}

	// These functions now use kernel driver - no user-mode API calls
	// Wrapper for stealth_memory functions
	NTSTATUS ReadProcessMemory(uint64_t src, void* dest, uint32_t size) {
		// Use stealth memory reading via kernel driver
		if (stealth_memory::read_memory(src, dest, size))
			return STATUS_SUCCESS;
		return STATUS_UNSUCCESSFUL;
	}
	NTSTATUS WriteProcessMemory(PVOID src, PVOID dest, DWORD size) {
		// Use stealth memory writing via kernel driver
		if (stealth_memory::write_memory(reinterpret_cast<uintptr_t>(dest), src, size))
			return STATUS_SUCCESS;
		return STATUS_UNSUCCESSFUL;
	}

	const UINT GetProcessThreadNumByID(DWORD dwPID)
	{
		// Use kernel driver - no CreateToolhelp32Snapshot
		// Would use kernel driver IOCTL to get thread count
		// Placeholder - implement via kernel driver
		return 0;
	}

	const UINT GetProcessId(const wchar_t* process_name) {
		UINT pid = 0;

		DWORD dwThreadCountMax = 0;

		// Use kernel driver for process enumeration - no CreateToolhelp32Snapshot
		// Would use kernel driver IOCTL to enumerate processes and find by name
		// Placeholder - implement via kernel driver
		// For now, return 0 (would be implemented via kernel driver)
		return pid;
	}


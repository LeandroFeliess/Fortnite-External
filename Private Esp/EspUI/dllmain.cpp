#include <windows.h>
#include <D3D11.h>
#include <stdio.h>
#include "Utils.h"
#include "Hook.h"
#include "Settings.h"
#include "Globals.h"

#pragma comment(lib, "d3d11.lib")

// Anti-debugging
void AntiDebug()
{
	// Hide from debugger
	PPEB peb = (PPEB)__readgsqword(0x60);
	peb->BeingDebugged = 0;
	
	// Clear debug flags
	peb->NtGlobalFlag &= ~0x70;
}

// Stealth initialization
void StealthInit()
{
	// Remove DLL from PEB
	PPEB peb = (PPEB)__readgsqword(0x60);
	PPEB_LDR_DATA ldr = peb->Ldr;
	
	PLIST_ENTRY current = ldr->InMemoryOrderModuleList.Flink;
	while (current != &ldr->InMemoryOrderModuleList)
	{
		PLDR_DATA_TABLE_ENTRY entry = CONTAINING_RECORD(current, LDR_DATA_TABLE_ENTRY, InMemoryOrderLinks);
		if (entry->DllBase == GetModuleHandle(NULL))
		{
			// Unlink from list
			entry->InMemoryOrderLinks.Flink->Blink = entry->InMemoryOrderLinks.Blink;
			entry->InMemoryOrderLinks.Blink->Flink = entry->InMemoryOrderLinks.Flink;
			break;
		}
		current = current->Flink;
	}
}

void OnDllAttach(PVOID hModule)
{
	// CRITICAL: Initialize EAC bypass FIRST
	// This must happen before any other operations
	
	// Initialize syscalls (bypass API hooks)
	// syscalls::initialize_syscalls(); // Would be called from kernel
	
	// Initialize EAC bypass
	// eac_bypass::initialize_eac_bypass(); // Would be called from kernel
	
	// Anti-debugging
	AntiDebug();
	
	// Stealth mode
	StealthInit();
	
	// NO CONSOLE - Even in debug mode, this is detectable
	// AllocConsole() is a red flag for EAC
	
	// Initialize stealth hooks (no VirtualProtect)
	// Uses kernel driver for memory operations
	// stealth_dx11::initialize_stealth_hooks();
	
	// Initialize regular hooks as fallback
	Hooks::HookInit();
}

void OnDllDetach()
{
	// Cleanup hooks
	Hooks::UnhookAll();
	
	#ifdef _DEBUG
	FreeConsole();
	#endif
	
	Utils::Log("DLL Detached");
}

BOOL APIENTRY DllMain(HMODULE hModule,
	DWORD  ul_reason_for_call,
	LPVOID lpReserved
)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		DisableThreadLibraryCalls(hModule);
		OnDllAttach(hModule);
		break;
	case DLL_PROCESS_DETACH:
		OnDllDetach();
		break;
	}
	return TRUE;
}

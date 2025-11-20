#include "anti_debug.hpp"
#include <ntifs.h>

namespace anti_debug
{
	void hide_from_debugger()
	{
		PEPROCESS current_process = PsGetCurrentProcess();
		if (!current_process)
			return;

		// Clear debug port
		clear_debug_port(current_process);
		
		// Remove debug flags
		remove_debug_flags(current_process);
	}

	void clear_debug_port(PEPROCESS process)
	{
		if (!process)
			return;

		// Clear DebugPort (offset varies by Windows version)
		// This is a simplified version - real implementation needs version detection
		PUCHAR process_base = reinterpret_cast<PUCHAR>(process);
		
		// Offset 0x420 for Windows 10 1909+
		// This should be dynamically determined
		HANDLE* debug_port = reinterpret_cast<HANDLE*>(process_base + 0x420);
		*debug_port = nullptr;
	}

	void remove_debug_flags(PEPROCESS process)
	{
		if (!process)
			return;

		PUCHAR process_base = reinterpret_cast<PUCHAR>(process);
		
		// Clear NoDebugInherit flag
		ULONG* flags = reinterpret_cast<ULONG*>(process_base + 0x440);
		*flags &= ~0x00000001; // Remove NoDebugInherit
	}

	void enable_anti_analysis()
	{
		// Hide from debugger
		hide_from_debugger();
		
		// Additional anti-analysis techniques
		// - Check for debugger presence
		// - Clear breakpoints
		// - Anti-VM techniques
		// - etc.
	}

	bool is_debugger_present()
	{
		PEPROCESS current_process = PsGetCurrentProcess();
		if (!current_process)
			return false;

		PUCHAR process_base = reinterpret_cast<PUCHAR>(current_process);
		HANDLE* debug_port = reinterpret_cast<HANDLE*>(process_base + 0x420);
		
		return *debug_port != nullptr;
	}
}


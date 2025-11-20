#pragma once
#include <ntifs.h>
#include <ntddk.h>

namespace anti_debug
{
	// Hide from debuggers
	void hide_from_debugger();
	
	// Clear debug port
	void clear_debug_port(PEPROCESS process);
	
	// Remove debug flags
	void remove_debug_flags(PEPROCESS process);
	
	// Anti-analysis techniques
	void enable_anti_analysis();
	
	// Check if being debugged
	bool is_debugger_present();
}


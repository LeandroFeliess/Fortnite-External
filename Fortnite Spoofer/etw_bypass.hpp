#pragma once
#include <ntifs.h>

// ETW (Event Tracing for Windows) bypass - EAC uses ETW for event logging
namespace etw_bypass
{
	// Disable ETW providers that EAC might use
	bool disable_eac_etw_providers();
	
	// Clear ETW callbacks
	bool clear_etw_callbacks();
	
	// Patch ETW functions to prevent logging
	bool patch_etw_functions();
	
	// Disable ETW completely (if possible)
	bool disable_etw_completely();
	
	// Hide from ETW tracing
	bool hide_from_etw_tracing();
	
	// Initialize ETW bypass
	bool initialize_etw_bypass();
}


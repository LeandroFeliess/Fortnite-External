#pragma once
#include <ntifs.h>
#include <fltKernel.h>

// Minifilter driver bypass - EAC may use minifilters for filesystem/registry monitoring
namespace minifilter_bypass
{
	// Unregister EAC minifilter drivers
	bool unregister_eac_minifilters();
	
	// Clear minifilter callbacks
	bool clear_minifilter_callbacks();
	
	// Hide from filesystem minifilter monitoring
	bool hide_from_filesystem_minifilters();
	
	// Hide from registry minifilter monitoring
	bool hide_from_registry_minifilters();
	
	// Bypass minifilter scanning
	bool bypass_minifilter_scanning();
	
	// Initialize minifilter bypass
	bool initialize_minifilter_bypass();
}


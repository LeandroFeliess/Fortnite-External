#pragma once
#include <ntifs.h>

namespace eac_bypass
{
	// EAC-specific bypass techniques
	namespace eac
	{
		// Clear EAC callbacks
		bool clear_eac_callbacks();
		
		// Bypass EAC memory scanning
		bool bypass_memory_scanning();
		
		// Hide from EAC process enumeration
		bool hide_from_eac_enumeration();
		
		// Bypass EAC kernel callbacks
		bool bypass_kernel_callbacks();
		
		// Clear EAC SSDT hooks
		bool clear_ssdt_hooks();
		
		// Bypass EAC thread enumeration
		bool bypass_thread_enumeration();
		
		// Clear EAC image load callbacks
		bool clear_image_load_callbacks();
		
		// Bypass EAC registry callbacks
		bool bypass_registry_callbacks();
		
		// Clear EAC object callbacks
		bool clear_object_callbacks();
		
		// Bypass EAC file system callbacks
		bool bypass_filesystem_callbacks();
	}

	// Initialize all EAC bypasses
	bool initialize_eac_bypass();
	
	// Cleanup EAC bypasses
	void cleanup_eac_bypass();
}


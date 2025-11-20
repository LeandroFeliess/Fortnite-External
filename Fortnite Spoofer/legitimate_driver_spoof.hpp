#pragma once
#include <ntifs.h>

// Make our driver look like a legitimate Windows driver
namespace legitimate_driver_spoof
{
	// Spoof driver as legitimate Windows driver
	bool spoof_as_legitimate_driver(PDRIVER_OBJECT driver_object);
	
	// Spoof driver name as legitimate driver
	bool spoof_driver_name(PDRIVER_OBJECT driver_object, const wchar_t* legitimate_name);
	
	// Spoof driver signature
	bool spoof_driver_signature(PDRIVER_OBJECT driver_object);
	
	// Spoof driver as known legitimate driver (e.g., disk.sys, storport.sys)
	bool spoof_as_system_driver(PDRIVER_OBJECT driver_object);
	
	// Hide driver completely (no enumeration possible)
	bool hide_driver_completely(PDRIVER_OBJECT driver_object);
	
	// Initialize legitimate driver spoofing
	bool initialize_legitimate_spoof(PDRIVER_OBJECT driver_object);
}


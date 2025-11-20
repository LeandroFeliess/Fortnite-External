#pragma once
#include <ntifs.h>

// Mock EAC detection methods to test if our bypasses work
namespace mock_eac_detection
{
	// Simulate EAC trying to detect our driver
	bool simulate_driver_scan();
	
	// Simulate EAC trying to detect ETW events
	bool simulate_etw_detection();
	
	// Simulate EAC trying to detect minifilter operations
	bool simulate_minifilter_detection();
	
	// Simulate EAC trying to detect memory operations
	bool simulate_memory_detection();
	
	// Simulate EAC trying to detect hypervisor
	bool simulate_hypervisor_detection();
	
	// Simulate EAC behavioral analysis
	bool simulate_behavioral_analysis();
	
	// Simulate EAC AI/ML detection
	bool simulate_ai_ml_detection();
	
	// Run all mock detection tests
	bool run_mock_detection_tests();
}


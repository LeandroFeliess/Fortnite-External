#pragma once
#include <ntifs.h>

// EAC (EasyAntiCheat) specific analysis and detection vectors
namespace eac_analysis
{
	// EAC detection methods (as of 2024-2025)
	struct EACDetectionMethods
	{
		// Kernel-level detection
		bool kernel_callbacks;          // Process/thread/image load callbacks
		bool ssdt_hooks;                // System call table hooks
		bool idt_hooks;                 // Interrupt descriptor table hooks
		bool driver_scanning;           // Scans for unknown drivers
		bool memory_integrity;          // Checks memory integrity
		
		// User-mode detection
		bool api_hooks;                 // Monitors API calls
		bool dll_injection;             // Detects DLL injection
		bool directx_hooks;             // Detects DirectX hooks
		bool process_enumeration;       // Enumerates processes
		bool thread_enumeration;        // Enumerates threads
		
		// Hardware-level detection (NEW 2025)
		bool tpm_verification;          // TPM (Trusted Platform Module) checks
		bool secure_boot_check;         // Secure Boot verification
		bool hypervisor_detection;     // Detects hypervisors
		bool hardware_fingerprinting;  // Hardware-based fingerprinting
		
		// Behavioral analysis
		bool pattern_analysis;          // Detects usage patterns
		bool timing_analysis;           // Detects timing anomalies
		bool memory_access_patterns;    // Monitors memory access patterns
		bool input_analysis;            // Analyzes input patterns
	};
	
	// Analyze current EAC detection capabilities
	EACDetectionMethods analyze_eac_detection();
	
	// Check if EAC is present
	bool is_eac_present();
	
	// Get EAC version/features
	uint32_t get_eac_version();
	
	// Check for new EAC features (TPM, Secure Boot, etc.)
	bool has_hardware_requirements();
}


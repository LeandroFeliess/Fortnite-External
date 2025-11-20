#pragma once
#include <ntifs.h>
#include "eac_analysis.hpp"

// Advanced EAC-specific bypasses based on actual EAC implementation
namespace eac_advanced_bypass
{
	// Clear PspCreateProcessNotifyRoutine (EAC uses this)
	bool clear_psp_create_process_notify();
	
	// Clear PspCreateThreadNotifyRoutine (EAC uses this)
	bool clear_psp_create_thread_notify();
	
	// Clear PspLoadImageNotifyRoutine (EAC monitors DLL loads)
	bool clear_psp_load_image_notify();
	
	// Clear ObRegisterCallbacks (EAC uses for process/thread monitoring)
	bool clear_ob_register_callbacks();
	
	// Bypass EAC's SSDT hooks
	bool bypass_eac_ssdt_hooks();
	
	// Bypass EAC's IDT hooks
	bool bypass_eac_idt_hooks();
	
	// Hide from EAC driver scanning
	bool hide_from_eac_driver_scan();
	
	// Bypass EAC memory integrity checks
	bool bypass_eac_memory_integrity();
	
	// Bypass EAC's API hook detection
	bool bypass_eac_api_hooks();
	
	// Bypass EAC's DirectX hook detection
	bool bypass_eac_directx_detection();
	
	// Bypass EAC's process enumeration
	bool bypass_eac_process_enum();
	
	// Bypass EAC's thread enumeration
	bool bypass_eac_thread_enum();
	
	// Bypass TPM verification (2025 requirement)
	bool bypass_tpm_verification();
	
	// Bypass Secure Boot check (2025 requirement)
	bool bypass_secure_boot_check();
	
	// Bypass EAC's behavioral analysis
	bool bypass_behavioral_analysis();
	
	// Bypass EAC's pattern detection
	bool bypass_pattern_detection();
	
	// Bypass EAC's timing analysis
	bool bypass_timing_analysis();
	
	// Initialize all advanced EAC bypasses
	bool initialize_advanced_eac_bypass();
}


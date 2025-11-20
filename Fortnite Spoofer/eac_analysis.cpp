#include "eac_analysis.hpp"
#include "pattern.hpp"
#include <ntifs.h>

namespace eac_analysis
{
	EACDetectionMethods analyze_eac_detection()
	{
		EACDetectionMethods methods = {};
		
		// Check for EAC driver
		UNICODE_STRING eac_driver_name = RTL_CONSTANT_STRING(L"\\Driver\\EasyAntiCheat");
		PDRIVER_OBJECT eac_driver = nullptr;
		
		ObReferenceObjectByName(&eac_driver_name, OBJ_CASE_INSENSITIVE, nullptr, 0,
			*IoDriverObjectType, KernelMode, nullptr, reinterpret_cast<PVOID*>(&eac_driver));
		
		if (eac_driver)
		{
			methods.kernel_callbacks = true;
			methods.driver_scanning = true;
			ObDereferenceObject(eac_driver);
		}
		
		// Check for EAC process
		PEPROCESS eac_process = nullptr;
		// Would search for EasyAntiCheat.exe process
		if (eac_process)
		{
			methods.api_hooks = true;
			methods.dll_injection = true;
			methods.directx_hooks = true;
		}
		
		// Check for hardware requirements (2025 update)
		// TPM check
		// Secure Boot check
		// These would be implemented
		
		return methods;
	}
	
	bool is_eac_present()
	{
		// Check for EAC driver
		UNICODE_STRING eac_driver_name = RTL_CONSTANT_STRING(L"\\Driver\\EasyAntiCheat");
		PDRIVER_OBJECT eac_driver = nullptr;
		
		NTSTATUS status = ObReferenceObjectByName(&eac_driver_name, OBJ_CASE_INSENSITIVE,
			nullptr, 0, *IoDriverObjectType, KernelMode, nullptr, reinterpret_cast<PVOID*>(&eac_driver));
		
		if (NT_SUCCESS(status) && eac_driver)
		{
			ObDereferenceObject(eac_driver);
			return true;
		}
		
		return false;
	}
	
	uint32_t get_eac_version()
	{
		// Would extract EAC version from driver/process
		// Placeholder
		return 0;
	}
	
	bool has_hardware_requirements()
	{
		// Check for TPM
		// Check for Secure Boot
		// These are new requirements (2025)
		return false; // Placeholder
	}
}


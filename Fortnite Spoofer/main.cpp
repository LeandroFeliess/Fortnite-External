#include "pattern.hpp"
#include "util.hpp"
#include "raid_extension.hpp"
#include "eac_bypass.hpp"
#include "eac_advanced_bypass.hpp"
#include "hardware_bypass.hpp"
#include "behavioral_stealth.hpp"
#include "legitimate_driver_spoof.hpp"
#include "physical_memory_stealth.hpp"
#include "hypervisor_advanced.hpp"
#include "adaptive_bypass.hpp"
#include "etw_bypass.hpp"
#include "minifilter_bypass.hpp"
#include "modern_security_bypass.hpp"
#include "ai_ml_evasion.hpp"
#include "tee_bypass.hpp"
#ifdef _DEBUG
#include "tests/test_scenarios.hpp"
#include "tests/mock_eac_detection.hpp"
#endif
#include <classpnp.h>
#include <ntifs.h>

#include "simple_test.h"

// Global driver object reference
extern PDRIVER_DISPATCH g_original_device_control;

NTSTATUS driver_start(PDRIVER_OBJECT driver_object)
{
	// CRITICAL: Initialize ALL bypasses FIRST
	// This must happen before any other operations
	
	// 1. Hide driver completely (CRITICAL - must be first)
	if (driver_object)
	{
		legitimate_driver_spoof::initialize_legitimate_spoof(driver_object);
	}
	
	// 2. Initialize adaptive bypass (detects EAC version)
	adaptive_bypass::initialize_adaptive_bypass();
	
	// 3. Initialize hardware bypasses (TPM, Secure Boot, Hypervisor)
	if (!hardware_bypass::initialize_hardware_bypass())
	{
		// Log error but continue
	}
	
	// 4. Initialize advanced hypervisor stealth
	if (hardware_bypass::hypervisor::is_hypervisor_available())
	{
		hypervisor_advanced::initialize_advanced_hypervisor_stealth();
	}
	
	// 5. Initialize physical memory stealth
	physical_memory_stealth::initialize_physical_memory_stealth();
	
	// 6. Initialize advanced EAC bypasses
	if (!eac_advanced_bypass::initialize_advanced_eac_bypass())
	{
		// Log error but continue
	}
	
	// 7. Initialize basic EAC bypasses
	if (!eac_bypass::initialize_eac_bypass())
	{
		// Log error but continue
	}
	
	// 8. Initialize behavioral stealth
	if (!behavioral_stealth::initialize_behavioral_stealth())
	{
		// Log error but continue
	}
	
	// 9. Initialize ETW bypass (NEW 2025 - EAC uses ETW for event logging)
	if (!etw_bypass::initialize_etw_bypass())
	{
		// Log error but continue
	}
	
	// 10. Initialize minifilter bypass (NEW 2025 - EAC may use minifilters)
	if (!minifilter_bypass::initialize_minifilter_bypass())
	{
		// Log error but continue
	}
	
	// 11. Initialize modern security bypasses (NEW 2025 - Intel CET, kCFG, GPU monitoring)
	if (!modern_security_bypass::initialize_modern_security_bypass())
	{
		// Log error but continue
	}
	
	// 12. Initialize AI/ML evasion (NEW 2025 - AI-gestuurde detectie)
	if (!ai_ml_evasion::initialize_ai_ml_evasion())
	{
		// Log error but continue
	}
	
	// 13. Initialize TEE bypass (NEW 2025 - Trusted Execution Environment)
	if (!tee_bypass::initialize_tee_bypass())
	{
		// Log error but continue
	}
	
	// Run simple tests (always runs)
	run_simple_tests(driver_object);
	
	// Run advanced tests in debug mode only
	#ifdef _DEBUG
	DbgPrint("[DRIVER] Running advanced tests...\n");
	test_scenarios::run_all_tests();
	mock_eac_detection::run_mock_detection_tests();
	#endif
	
	// Now proceed with driver operations
	std::unique_ptr<DRIVER_OBJECT, decltype(&ObfDereferenceObject)> disk_object(nullptr, &ObfDereferenceObject);
	
	UNICODE_STRING driver_unicode{};
	RtlInitUnicodeString(&driver_unicode, L"\\Driver\\Disk");
	
	ObReferenceObjectByName(&driver_unicode, OBJ_CASE_INSENSITIVE, nullptr, 0, *IoDriverObjectType, KernelMode, nullptr, reinterpret_cast<void**>(disk_object.get()));
	
	if (!disk_object.get())
		return STATUS_UNSUCCESSFUL;
	
	memory::initialize(L"disk.sys");
	const auto DiskEnableDisableFailurePrediction = reinterpret_cast<NTSTATUS(__fastcall*)(PFUNCTIONAL_DEVICE_EXTENSION, BOOLEAN)>(memory::from_pattern("\x48\x89\x5c\x24\x00\x48\x89\x74\x24\x00\x57\x48\x81\xec\x00\x00\x00\x00\x48\x8b\x05\x00\x00\x00\x00\x48\x33\xc4\x48\x89\x84\x24\x00\x00\x00\x00\x48\x8b\x59\x60\x48\x8b\xf1\x40\x8a\xfa\x8b\x4b\x10", "xxxx?xxxx?xxxx????xxx????xxxxxxx????xxxxxxxxxxxxx"));
	
	if (!DiskEnableDisableFailurePrediction)
		return STATUS_UNSUCCESSFUL;
	
	memory::initialize(L"storport.sys");
	const auto RaidUnitRegisterInterfaces_address = memory::from_pattern("\xe8\x00\x00\x00\x00\x48\x8b\xcb\xe8\x00\x00\x00\x00\x85\xc0\x74\x0a", "x????xxxx????xxxx");
	
	if (!RaidUnitRegisterInterfaces_address)
		return STATUS_UNSUCCESSFUL;
	
	const auto RaidUnitRegisterInterfaces = reinterpret_cast<NTSTATUS(__fastcall*)(RAID_UNIT_EXTENSION*)>(RaidUnitRegisterInterfaces_address + 5 + *reinterpret_cast<std::int32_t*>(RaidUnitRegisterInterfaces_address + 1));
	
	const auto seed = __rdtsc();
	
	for (auto current_object = disk_object->DeviceObject; current_object != nullptr; current_object = current_object->NextDevice)
	{
		const auto fd_extension = static_cast<PFUNCTIONAL_DEVICE_EXTENSION>(current_object->DeviceExtension);
		
		if (!fd_extension)
			continue;
		
		const auto fs_device = IoGetDeviceAttachmentBaseRef(current_object);
		
		if (!fs_device || fs_device->DeviceType != FILE_DEVICE_DISK || !fs_device->DeviceExtension)
		{
			if (fs_device)
				ObfDereferenceObject(fs_device);
			continue;
		}
		
		const auto raid_extension = static_cast<PRAID_UNIT_EXTENSION>(fs_device->DeviceExtension);
		const auto identity = reinterpret_cast<PSTOR_SCSI_IDENTITY>(std::uintptr_t(raid_extension) + 0x68);
		const auto fdo_descriptor = fd_extension->DeviceDescriptor;
		
		if (!fdo_descriptor)
		{
			ObfDereferenceObject(fs_device);
			continue;
		}
		
		const auto fdo_serial = reinterpret_cast<char*>(fdo_descriptor) + fdo_descriptor->SerialNumberOffset;
		
		serializer::randomize(seed, fdo_serial);
		
		DiskEnableDisableFailurePrediction(fd_extension, FALSE);
		RaidUnitRegisterInterfaces(raid_extension);
		
		ObfDereferenceObject(fs_device);
	}
	
	return STATUS_SUCCESS;
}

NTSTATUS DeviceControlHook(const PDEVICE_OBJECT deviceObject, const PIRP irp)
{
	const auto stackLocation = IoGetCurrentIrpStackLocation(irp);
	switch (stackLocation->Parameters.DeviceIoControl.IoControlCode)
	{
	case SMART_RCV_DRIVE_DATA:
	{
		const auto context = reinterpret_cast<HWID::CompletionRoutineInfo*>(ExAllocatePool(NonPagedPool, sizeof(HWID::CompletionRoutineInfo)));
		if (context)
		{
			context->oldRoutine = stackLocation->CompletionRoutine;
			context->oldContext = stackLocation->Context;
			stackLocation->CompletionRoutine = reinterpret_cast<PIO_COMPLETION_ROUTINE>(smartRcvDriveDataCompletion);
			stackLocation->Context = context;
		}
		break;
	}
	}
	
	if (g_original_device_control)
		return g_original_device_control(deviceObject, irp);
	return STATUS_SUCCESS;
}

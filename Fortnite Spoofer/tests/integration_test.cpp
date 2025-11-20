#include "test_scenarios.hpp"
#include <ntifs.h>

// Integration test - tests the complete initialization flow
extern "C" NTSTATUS DriverEntry(PDRIVER_OBJECT DriverObject, PUNICODE_STRING RegistryPath)
{
	UNREFERENCED_PARAMETER(RegistryPath);
	
	DbgPrint("[INTEGRATION TEST] Driver Entry - Starting Integration Tests\n");
	
	// Run all test scenarios
	bool all_tests_passed = test_scenarios::run_all_tests();
	
	if (all_tests_passed)
	{
		DbgPrint("[INTEGRATION TEST] ✅ All tests passed!\n");
		DbgPrint("[INTEGRATION TEST] System is ready for use.\n");
	}
	else
	{
		DbgPrint("[INTEGRATION TEST] ⚠️ Some tests failed. Review results above.\n");
		DbgPrint("[INTEGRATION TEST] System may not be fully protected.\n");
	}
	
	// Set up driver unload
	DriverObject->DriverUnload = [](PDRIVER_OBJECT) {
		DbgPrint("[INTEGRATION TEST] Driver unloading\n");
	};
	
	return STATUS_SUCCESS;
}


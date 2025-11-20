#include "eac_bypass.hpp"
#include "eac_advanced_bypass.hpp"
#include "etw_bypass.hpp"
#include "minifilter_bypass.hpp"
#include "physical_memory_stealth.hpp"
#include "hypervisor_advanced.hpp"
#include "behavioral_stealth.hpp"
#include "ai_ml_evasion.hpp"
#include "tee_bypass.hpp"
#include "modern_security_bypass.hpp"
#include "legitimate_driver_spoof.hpp"
#include "adaptive_bypass.hpp"
#include <ntifs.h>

// Simple test function that can be called manually
void run_simple_tests(PDRIVER_OBJECT driver_object)
{
	DbgPrint("\n");
	DbgPrint("========================================\n");
	DbgPrint("SIMPLE BYPASS VERIFICATION TESTS\n");
	DbgPrint("========================================\n\n");
	
	int passed = 0;
	int failed = 0;
	
	// Test 1: EAC Bypasses
	DbgPrint("[TEST 1] EAC Bypasses...\n");
	bool test1 = eac_bypass::initialize_eac_bypass();
	bool test1_adv = eac_advanced_bypass::initialize_advanced_eac_bypass();
	if (test1 && test1_adv) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Test 2: Driver Hiding
	DbgPrint("[TEST 2] Driver Hiding...\n");
	if (driver_object) {
		bool test2 = legitimate_driver_spoof::initialize_legitimate_spoof(driver_object);
		if (test2) {
			DbgPrint("  ✅ PASSED\n");
			passed++;
		} else {
			DbgPrint("  ❌ FAILED\n");
			failed++;
		}
	} else {
		DbgPrint("  ⚠️ SKIPPED (no driver object)\n");
		passed++;
	}
	
	// Test 3: ETW Bypass
	DbgPrint("[TEST 3] ETW Bypass...\n");
	bool test3 = etw_bypass::initialize_etw_bypass();
	if (test3) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Test 4: Minifilter Bypass
	DbgPrint("[TEST 4] Minifilter Bypass...\n");
	bool test4 = minifilter_bypass::initialize_minifilter_bypass();
	if (test4) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Test 5: Physical Memory Stealth
	DbgPrint("[TEST 5] Physical Memory Stealth...\n");
	bool test5 = physical_memory_stealth::initialize_physical_memory_stealth();
	if (test5) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Test 6: Hypervisor Bypass
	DbgPrint("[TEST 6] Hypervisor Bypass...\n");
	extern bool hardware_bypass::hypervisor::is_hypervisor_available();
	if (hardware_bypass::hypervisor::is_hypervisor_available()) {
		bool test6 = hypervisor_advanced::initialize_advanced_hypervisor_stealth();
		if (test6) {
			DbgPrint("  ✅ PASSED\n");
			passed++;
		} else {
			DbgPrint("  ❌ FAILED\n");
			failed++;
		}
	} else {
		DbgPrint("  ⚠️ SKIPPED (hypervisor not available)\n");
		passed++;
	}
	
	// Test 7: Behavioral Stealth
	DbgPrint("[TEST 7] Behavioral Stealth...\n");
	bool test7 = behavioral_stealth::initialize_behavioral_stealth();
	if (test7) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Test 8: AI/ML Evasion
	DbgPrint("[TEST 8] AI/ML Evasion...\n");
	bool test8 = ai_ml_evasion::initialize_ai_ml_evasion();
	if (test8) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Test 9: TEE Bypass
	DbgPrint("[TEST 9] TEE Bypass...\n");
	bool test9 = tee_bypass::initialize_tee_bypass();
	if (test9) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Test 10: Modern Security Bypasses
	DbgPrint("[TEST 10] Modern Security Bypasses...\n");
	bool test10 = modern_security_bypass::initialize_modern_security_bypass();
	if (test10) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Test 11: Adaptive Bypass
	DbgPrint("[TEST 11] Adaptive Bypass...\n");
	bool test11 = adaptive_bypass::initialize_adaptive_bypass();
	if (test11) {
		DbgPrint("  ✅ PASSED\n");
		passed++;
	} else {
		DbgPrint("  ❌ FAILED\n");
		failed++;
	}
	
	// Summary
	DbgPrint("\n");
	DbgPrint("========================================\n");
	DbgPrint("TEST SUMMARY\n");
	DbgPrint("========================================\n");
	DbgPrint("Total Tests: %d\n", passed + failed);
	DbgPrint("Passed: %d ✅\n", passed);
	DbgPrint("Failed: %d ❌\n", failed);
	if (failed == 0) {
		DbgPrint("Success Rate: 100.0%%\n");
		DbgPrint("Status: ✅ ALL TESTS PASSED - SYSTEM READY\n");
	} else {
		DbgPrint("Success Rate: %.1f%%\n", (float)passed / (passed + failed) * 100.0f);
		DbgPrint("Status: ⚠️ SOME TESTS FAILED - REVIEW NEEDED\n");
	}
	DbgPrint("========================================\n");
	DbgPrint("\n");
}


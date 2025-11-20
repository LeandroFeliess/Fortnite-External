#include "stealth.hpp"
#include <ntifs.h>

namespace stealth
{
	void hide_driver(PDRIVER_OBJECT driver_object)
	{
		if (!driver_object)
			return;

		// Unlink driver from module list
		PLIST_ENTRY current_entry = driver_object->DriverSection;
		if (current_entry)
		{
			PLIST_ENTRY prev_entry = current_entry->Blink;
			PLIST_ENTRY next_entry = current_entry->Flink;

			if (prev_entry)
				prev_entry->Flink = next_entry;
			if (next_entry)
				next_entry->Blink = prev_entry;

			// Clear pointers
			current_entry->Flink = current_entry;
			current_entry->Blink = current_entry;
		}
	}

	void unlink_process(PEPROCESS process)
	{
		if (!process)
			return;

		// Unlink from active process list
		// This is a simplified version
		// Real implementation needs to handle EPROCESS structure properly
		
		PLIST_ENTRY active_process_links = reinterpret_cast<PLIST_ENTRY>(
			reinterpret_cast<PUCHAR>(process) + 0x448); // Offset varies by Windows version

		if (active_process_links->Flink && active_process_links->Blink)
		{
			active_process_links->Blink->Flink = active_process_links->Flink;
			active_process_links->Flink->Blink = active_process_links->Blink;
			
			active_process_links->Flink = active_process_links;
			active_process_links->Blink = active_process_links;
		}
	}

	void hide_threads(PEPROCESS process)
	{
		if (!process)
			return;

		// Hide threads from enumeration
		// Implementation would iterate through thread list and unlink
		// This is a placeholder
	}

	void clear_callbacks()
	{
		// Clear various callbacks that could be used for detection
		// - Process creation callbacks
		// - Thread creation callbacks
		// - Image load callbacks
		// etc.
	}

	void remove_hook_detection()
	{
		// Remove hooks that could be detected
		// - SSDT hooks
		// - IDT hooks
		// - IRP hooks (if not needed)
		// etc.
	}

	NTSTATUS stealth_read_memory(HANDLE process_id, PVOID address, PVOID buffer, SIZE_T size)
	{
		// Use physical memory reading for stealth
		// This bypasses some detection methods
		
		PEPROCESS process = nullptr;
		NTSTATUS status = PsLookupProcessByProcessId(process_id, &process);
		if (!NT_SUCCESS(status))
			return status;

		// Get physical address
		PHYSICAL_ADDRESS phys_addr = MmGetPhysicalAddress(address);
		if (phys_addr.QuadPart == 0)
		{
			ObDereferenceObject(process);
			return STATUS_INVALID_ADDRESS;
		}

		// Map and read
		PVOID mapped = MmMapIoSpaceEx(phys_addr, size, PAGE_READONLY);
		if (!mapped)
		{
			ObDereferenceObject(process);
			return STATUS_INSUFFICIENT_RESOURCES;
		}

		RtlCopyMemory(buffer, mapped, size);
		MmUnmapIoSpace(mapped, size);

		ObDereferenceObject(process);
		return STATUS_SUCCESS;
	}

	NTSTATUS stealth_write_memory(HANDLE process_id, PVOID address, PVOID buffer, SIZE_T size)
	{
		// Similar to stealth_read_memory but for writing
		// Use physical memory access
		
		PEPROCESS process = nullptr;
		NTSTATUS status = PsLookupProcessByProcessId(process_id, &process);
		if (!NT_SUCCESS(status))
			return status;

		PHYSICAL_ADDRESS phys_addr = MmGetPhysicalAddress(address);
		if (phys_addr.QuadPart == 0)
		{
			ObDereferenceObject(process);
			return STATUS_INVALID_ADDRESS;
		}

		PVOID mapped = MmMapIoSpaceEx(phys_addr, size, PAGE_READWRITE);
		if (!mapped)
		{
			ObDereferenceObject(process);
			return STATUS_INSUFFICIENT_RESOURCES;
		}

		RtlCopyMemory(mapped, buffer, size);
		MmUnmapIoSpace(mapped, size);

		ObDereferenceObject(process);
		return STATUS_SUCCESS;
	}
}


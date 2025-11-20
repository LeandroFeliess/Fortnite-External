#include "advanced_memory.hpp"
#include <ntifs.h>

namespace advanced_memory
{
	NTSTATUS read_physical_memory(PVOID physical_address, PVOID buffer, SIZE_T size, PSIZE_T bytes_read)
	{
		if (!physical_address || !buffer || !size)
			return STATUS_INVALID_PARAMETER;

		PHYSICAL_ADDRESS phys_addr;
		phys_addr.QuadPart = reinterpret_cast<LONGLONG>(physical_address);

		// Map physical memory
		PVOID mapped_memory = MmMapIoSpaceEx(phys_addr, size, PAGE_READONLY);
		if (!mapped_memory)
			return STATUS_INSUFFICIENT_RESOURCES;

		// Copy memory
		RtlCopyMemory(buffer, mapped_memory, size);
		if (bytes_read)
			*bytes_read = size;

		// Unmap
		MmUnmapIoSpace(mapped_memory, size);

		return STATUS_SUCCESS;
	}

	NTSTATUS read_virtual_memory(HANDLE process_id, PVOID virtual_address, PVOID buffer, SIZE_T size, PSIZE_T bytes_read)
	{
		if (!virtual_address || !buffer || !size)
			return STATUS_INVALID_PARAMETER;

		PEPROCESS process = nullptr;
		NTSTATUS status = PsLookupProcessByProcessId(process_id, &process);
		if (!NT_SUCCESS(status))
			return status;

		KAPC_STATE apc_state;
		KeStackAttachProcess(process, &apc_state);

		__try
		{
			RtlCopyMemory(buffer, virtual_address, size);
			if (bytes_read)
				*bytes_read = size;
			status = STATUS_SUCCESS;
		}
		__except(EXCEPTION_EXECUTE_HANDLER)
		{
			status = GetExceptionCode();
		}

		KeUnstackDetachProcess(&apc_state);
		ObDereferenceObject(process);

		return status;
	}

	NTSTATUS write_virtual_memory(HANDLE process_id, PVOID virtual_address, PVOID buffer, SIZE_T size, PSIZE_T bytes_written)
	{
		if (!virtual_address || !buffer || !size)
			return STATUS_INVALID_PARAMETER;

		PEPROCESS process = nullptr;
		NTSTATUS status = PsLookupProcessByProcessId(process_id, &process);
		if (!NT_SUCCESS(status))
			return status;

		KAPC_STATE apc_state;
		KeStackAttachProcess(process, &apc_state);

		__try
		{
			RtlCopyMemory(virtual_address, buffer, size);
			if (bytes_written)
				*bytes_written = size;
			status = STATUS_SUCCESS;
		}
		__except(EXCEPTION_EXECUTE_HANDLER)
		{
			status = GetExceptionCode();
		}

		KeUnstackDetachProcess(&apc_state);
		ObDereferenceObject(process);

		return status;
	}

	PVOID scan_pattern(PVOID base_address, SIZE_T region_size, const char* pattern, const char* mask)
	{
		if (!base_address || !region_size || !pattern || !mask)
			return nullptr;

		SIZE_T pattern_length = strlen(mask);
		if (pattern_length == 0 || pattern_length > region_size)
			return nullptr;

		PUCHAR current = static_cast<PUCHAR>(base_address);
		PUCHAR end = current + region_size - pattern_length;

		for (; current <= end; ++current)
		{
			bool found = true;
			for (SIZE_T i = 0; i < pattern_length; ++i)
			{
				if (mask[i] == 'x' && pattern[i] != current[i])
				{
					found = false;
					break;
				}
			}
			if (found)
				return current;
		}

		return nullptr;
	}

	NTSTATUS get_process_base(HANDLE process_id, PVOID* base_address)
	{
		if (!base_address)
			return STATUS_INVALID_PARAMETER;

		PEPROCESS process = nullptr;
		NTSTATUS status = PsLookupProcessByProcessId(process_id, &process);
		if (!NT_SUCCESS(status))
			return status;

		*base_address = PsGetProcessSectionBaseAddress(process);
		ObDereferenceObject(process);

		return STATUS_SUCCESS;
	}
}


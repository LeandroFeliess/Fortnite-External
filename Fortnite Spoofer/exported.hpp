#pragma once
#include <ntifs.h>
#include <ntddk.h>

// Exported kernel functions
extern "C" {
	NTKERNELAPI NTSTATUS NTAPI ZwQuerySystemInformation(
		IN SYSTEM_INFORMATION_CLASS SystemInformationClass,
		OUT PVOID SystemInformation,
		IN ULONG SystemInformationLength,
		OUT PULONG ReturnLength OPTIONAL
	);
}


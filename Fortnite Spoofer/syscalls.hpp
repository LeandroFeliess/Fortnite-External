#pragma once
#include <ntifs.h>
#include <cstdint>

// Direct syscalls to avoid API hooks
namespace syscalls
{
	// Syscall numbers (these need to be dynamically resolved)
	extern uint32_t syscall_NtReadVirtualMemory;
	extern uint32_t syscall_NtWriteVirtualMemory;
	extern uint32_t syscall_NtProtectVirtualMemory;
	extern uint32_t syscall_NtQueryVirtualMemory;
	extern uint32_t syscall_NtAllocateVirtualMemory;
	extern uint32_t syscall_NtFreeVirtualMemory;
	extern uint32_t syscall_NtQuerySystemInformation;
	extern uint32_t syscall_NtQueryInformationProcess;
	extern uint32_t syscall_NtSetInformationThread;
	extern uint32_t syscall_NtCreateThreadEx;
	extern uint32_t syscall_NtOpenProcess;
	extern uint32_t syscall_NtClose;

	// Initialize syscall numbers
	bool initialize_syscalls();

	// Direct syscall wrappers
	NTSTATUS NtReadVirtualMemory_syscall(
		HANDLE ProcessHandle,
		PVOID BaseAddress,
		PVOID Buffer,
		SIZE_T BufferSize,
		PSIZE_T NumberOfBytesRead
	);

	NTSTATUS NtWriteVirtualMemory_syscall(
		HANDLE ProcessHandle,
		PVOID BaseAddress,
		PVOID Buffer,
		SIZE_T BufferSize,
		PSIZE_T NumberOfBytesWritten
	);

	NTSTATUS NtProtectVirtualMemory_syscall(
		HANDLE ProcessHandle,
		PVOID* BaseAddress,
		PSIZE_T RegionSize,
		ULONG NewProtect,
		PULONG OldProtect
	);

	NTSTATUS NtQueryVirtualMemory_syscall(
		HANDLE ProcessHandle,
		PVOID BaseAddress,
		MEMORY_INFORMATION_CLASS MemoryInformationClass,
		PVOID MemoryInformation,
		SIZE_T MemoryInformationLength,
		PSIZE_T ReturnLength
	);

	NTSTATUS NtAllocateVirtualMemory_syscall(
		HANDLE ProcessHandle,
		PVOID* BaseAddress,
		ULONG_PTR ZeroBits,
		PSIZE_T RegionSize,
		ULONG AllocationType,
		ULONG Protect
	);

	NTSTATUS NtFreeVirtualMemory_syscall(
		HANDLE ProcessHandle,
		PVOID* BaseAddress,
		PSIZE_T RegionSize,
		ULONG FreeType
	);

	NTSTATUS NtQuerySystemInformation_syscall(
		SYSTEM_INFORMATION_CLASS SystemInformationClass,
		PVOID SystemInformation,
		ULONG SystemInformationLength,
		PULONG ReturnLength
	);

	NTSTATUS NtQueryInformationProcess_syscall(
		HANDLE ProcessHandle,
		PROCESSINFOCLASS ProcessInformationClass,
		PVOID ProcessInformation,
		ULONG ProcessInformationLength,
		PULONG ReturnLength
	);

	NTSTATUS NtSetInformationThread_syscall(
		HANDLE ThreadHandle,
		THREADINFOCLASS ThreadInformationClass,
		PVOID ThreadInformation,
		ULONG ThreadInformationLength
	);

	NTSTATUS NtCreateThreadEx_syscall(
		PHANDLE ThreadHandle,
		ACCESS_MASK DesiredAccess,
		PVOID ObjectAttributes,
		HANDLE ProcessHandle,
		PVOID StartRoutine,
		PVOID Argument,
		ULONG CreateFlags,
		SIZE_T ZeroBits,
		SIZE_T SizeOfStackCommit,
		SIZE_T SizeOfStackReserve,
		PVOID BytesBuffer
	);

	NTSTATUS NtOpenProcess_syscall(
		PHANDLE ProcessHandle,
		ACCESS_MASK DesiredAccess,
		PVOID ObjectAttributes,
		PVOID ClientId
	);

	NTSTATUS NtClose_syscall(HANDLE Handle);
}

